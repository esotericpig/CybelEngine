/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "renderer.h"

#include "cybel/core/cybel_error.h"
#include "cybel/renderer/gl_common.h"
#include "cybel/wraps/sdl.h"

#if defined(CYBEL_RENDERER_GLES)
  #include "cybel/renderer/gles/renderer.h"
#else // CYBEL_RENDERER_GL
  #include "cybel/renderer/gl/renderer.h"
#endif

#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>

namespace cybel {

std::unique_ptr<Renderer> Renderer::build(AssetMan& assets,const Size2i& size,const Size2i& target_size,
                                          const Color4f& clear_color) {
#if defined(CYBEL_RENDERER_GLES)
  using RendererImp = gles::Renderer;
#else // CYBEL_RENDERER_GL
  using RendererImp = gl::Renderer;
#endif

  return std::make_unique<RendererImp>(assets,size,target_size,clear_color);
}

Renderer::Renderer(AssetMan& assets,const Size2i& size,const Size2i& target_size,const Color4f& clear_color)
  : asset_man_{assets},
    clear_color_{clear_color},
    font_atlas_brush_{*this,asset_man_.missing_font_atlas()} {
  // Ensure 1+ to prevent divides by 0.
  view_.init_size.w = std::max(static_cast<float>(size.w),1.0f);
  view_.init_size.h = std::max(static_cast<float>(size.h),1.0f);
  view_.size = view_.init_size;
  // Ensure 1+ to prevent divides by 0.
  view_.target_size.w = std::max(static_cast<float>(target_size.w),1.0f);
  view_.target_size.h = std::max(static_cast<float>(target_size.h),1.0f);

  reinit_gpu();
}

void Renderer::reinit_gpu() {
  GlCommon::clear_errors();
  GLenum error = GL_NO_ERROR;

  int depth_bits{};

  SDL_GL_GetAttribute(SDL_GL_DEPTH_SIZE,&depth_bits);
  std::cout << "[INFO] Renderer depth bits: " << depth_bits << ".\n";

  glClearColor(clear_color_.r,clear_color_.g,clear_color_.b,clear_color_.a);

  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

  glEnable(GL_BLEND);
  set_blend(kDefaultBlendMode);

  error = glGetError();

  if(error != GL_NO_ERROR) {
    throw CybelError{"Failed to init Renderer: {}.",GlCommon::fetch_error_str(error)};
  }
}

void Renderer::on_gpu_context_loss(GpuContextKey) {}

void Renderer::on_gpu_context_restore(GpuContextKey) {
  GlCommon::clear_errors();
  reinit_gpu();

  font_atlas_brush_.set_font(asset_man_.missing_font_atlas());
}

void Renderer::on_gpu_gfx_reload(GpuContextKey) {
  font_atlas_brush_.set_font(asset_man_.missing_font_atlas());
}

void Renderer::sync_size() {
  resize(view_.size.to_size2<int>());
}

void Renderer::resize(const Size2i& size) {
  // Allow resize even if the width & height haven't changed.
  // - If decide to change this logic, need to allow force resize so can resize on init.

  // Ensure 1+ to prevent divides by 0.
  view_.size.w = static_cast<float>(std::max(size.w,1));
  view_.size.h = static_cast<float>(std::max(size.h,1));

  // Should never be 0, due to check in ctor.
  assert(view_.target_size.w > 0.0f && view_.target_size.h > 0.0f);

  view_.scale.x = view_.size.w / view_.target_size.w;
  view_.scale.y = view_.size.h / view_.target_size.h;
  view_.aspect_scale = std::min(view_.scale.x,view_.scale.y);

  glViewport(0,0,static_cast<int>(view_.size.w),static_cast<int>(view_.size.h));
}

void Renderer::clear_view() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

Renderer& Renderer::begin_auto_center_scale() {
  return begin_auto_anchor_scale(Pos2f{0.5f,0.5f});
}

Renderer& Renderer::begin_auto_anchor_scale(const Pos2f& anchor) {
  scale_.x = view_.aspect_scale;
  scale_.y = view_.aspect_scale;
  aspect_scale_ = view_.aspect_scale;

  offset_.x = (view_.size.w - (view_.target_size.w * scale_.x)) * anchor.x;
  offset_.y = (view_.size.h - (view_.target_size.h * scale_.y)) * anchor.y;

  return *this;
}

Renderer& Renderer::begin_auto_scale() {
  scale_.x = view_.scale.x;
  scale_.y = view_.scale.y;
  aspect_scale_ = view_.aspect_scale;

  return *this;
}

Renderer& Renderer::end_scale() {
  offset_.x = 0.0f;
  offset_.y = 0.0f;
  scale_.x = 1.0f;
  scale_.y = 1.0f;
  aspect_scale_ = 1.0f;

  return *this;
}

Renderer& Renderer::begin_add_alpha_blend() {
  return begin_blend(kAddAlphaBlendMode);
}

Renderer& Renderer::begin_blend(const BlendMode& mode) {
  if(mode == blend_mode_) { return *this; }

  flush_draws();
  set_blend(mode);

  return *this;
}

Renderer& Renderer::end_blend() {
  return begin_blend(kDefaultBlendMode);
}

void Renderer::set_blend(const BlendMode& mode) {
  glBlendEquation(mode.equation);
  glBlendFunc(mode.src_factor,mode.dest_factor);
  blend_mode_ = mode;
}

Renderer& Renderer::begin_color(const Color4f& color) {
  color_ = color;

  return *this;
}

Renderer& Renderer::end_color() {
  color_ = ColorConsts::kWhite;

  return *this;
}

Renderer& Renderer::begin_rotate(float angle_degrees,const Pos3f& axis) {
  push_model_matrix();
  rotate_model_matrix(angle_degrees,axis);
  update_model_matrix();

  return *this;
}

Renderer& Renderer::begin_rotate(float angle_degrees,const Pos3f& pivot,const Pos3f& axis) {
  const Pos3f scaled_pivot = calc_scaled_pos(pivot);

  push_model_matrix();
  translate_model_matrix(scaled_pivot);
  rotate_model_matrix(angle_degrees,axis);
  translate_model_matrix(-scaled_pivot);
  update_model_matrix();

  return *this;
}

Renderer& Renderer::end_rotate() {
  pop_model_matrix();

  return *this;
}

Renderer& Renderer::draw_quad(const Pos3f& pos,const Size2f& size,const Color4f& color) {
  const auto scaled_size = calc_scaled_size(size);

  if(scaled_size.w == 0.0f || scaled_size.h == 0.0f) { return *this; }

  const auto scaled_pos = calc_scaled_pos(pos);
  const auto picked_color = pick_color(color);

  draw_quad_raw(scaled_pos,scaled_size,picked_color);

  return *this;
}

Renderer& Renderer::draw_quad(const Pos3f& pos,const DrawQuadParams& p) {
  const auto scaled_size = calc_scaled_size(p.size,p.scale,p.scales);

  if(scaled_size.w == 0.0f || scaled_size.h == 0.0f) { return *this; }

  const auto scaled_pos = calc_scaled_pos(pos);
  const auto picked_color = pick_color(p.color);

  if(p.rot_angle == 0.0f) {
    draw_quad_raw(scaled_pos,scaled_size,picked_color);
  } else {
    const auto scaled_rot_pivot = calc_scaled_rot_pivot(
      scaled_pos,scaled_size,p.rot_angle,p.rot_pivot,p.rot_offset
    );

    draw_quad_raw(scaled_pos,scaled_size,picked_color,p.rot_angle,scaled_rot_pivot,p.rot_axis);
  }

  return *this;
}

void Renderer::draw_quad_raw(const Pos3f& pos,const Size2f& size,const Color4f& color,float rot_angle,
                             const Pos3f& rot_pivot,const Pos3f& rot_axis) {
  push_model_matrix();
  translate_model_matrix(rot_pivot);
  rotate_model_matrix(rot_angle,rot_axis);
  translate_model_matrix(-rot_pivot);
  update_model_matrix();

  draw_quad_raw(pos,size,color);

  pop_model_matrix();
}

Renderer& Renderer::draw(const Texture& texture,const Pos3f& pos,const Size2f& size,const Color4f& tint) {
  return draw_texture_imp(texture.handle(),pos,texture.size(),size,tint,texture.tex_size(),
                          texture.src_rect());
}

Renderer& Renderer::draw(const Texture& texture,const Pos3f& pos,const Color4f& tint) {
  return draw_texture_imp(texture.handle(),pos,texture.size(),tint,texture.tex_size(),texture.src_rect());
}

Renderer& Renderer::draw(const Texture& texture,const Pos3f& pos,const DrawTextureParams& p) {
  return draw_texture_imp(texture.handle(),pos,texture.size(),p,texture.tex_size(),texture.src_rect());
}

Renderer& Renderer::draw_texture_imp(GLuint handle,const Pos3f& pos,const Size2f& size,
                                     const Size2f& custom_size,const Color4f& tint,const Size2f& tex_size,
                                     const Rect4f& src_rect) {
  return draw_texture_imp(handle,pos,pick_size(size,custom_size),tint,tex_size,src_rect);
}

Renderer& Renderer::draw_texture_imp(GLuint handle,const Pos3f& pos,const Size2f& size,const Color4f& tint,
                                     const Size2f& tex_size,const Rect4f& src_rect) {
  auto scaled_size = calc_scaled_size(size);

  if(scaled_size.w == 0.0f || scaled_size.h == 0.0f) { return *this; }

  bool flip_w = false;
  bool flip_h = false;

  if(scaled_size.w < 0.0f) {
    scaled_size.w = -scaled_size.w;
    flip_w = true;
  }
  if(scaled_size.h < 0.0f) {
    scaled_size.h = -scaled_size.h;
    flip_h = true;
  }

  const auto scaled_pos = calc_scaled_pos(pos);
  const auto picked_tint = pick_color(tint);
  const auto uv_bounds = calc_uv_bounds(tex_size,src_rect,flip_w,flip_h);

  draw_texture_raw(handle,scaled_pos,scaled_size,picked_tint,uv_bounds);

  return *this;
}

Renderer& Renderer::draw_texture_imp(GLuint handle,const Pos3f& pos,const Size2f& size,
                                     const DrawTextureParams& p,const Size2f& tex_size,
                                     const Rect4f& src_rect) {
  const auto picked_size = pick_size(size,p.size);
  auto scaled_size = calc_scaled_size(picked_size,p.scale,p.scales);

  if(scaled_size.w == 0.0f || scaled_size.h == 0.0f) { return *this; }

  bool flip_w = p.flip_w;
  bool flip_h = p.flip_h;

  if(scaled_size.w < 0.0f) {
    scaled_size.w = -scaled_size.w;
    flip_w = true;
  }
  if(scaled_size.h < 0.0f) {
    scaled_size.h = -scaled_size.h;
    flip_h = true;
  }

  const auto scaled_pos = calc_scaled_pos(pos);
  const auto picked_tint = pick_color(p.tint);
  const auto uv_bounds = calc_uv_bounds(tex_size,src_rect,p.src_scale,p.src_scales,p.src_rect,flip_w,flip_h);

  if(p.rot_angle == 0.0f) {
    draw_texture_raw(handle,scaled_pos,scaled_size,picked_tint,uv_bounds);
  } else {
    const auto scaled_rot_pivot = calc_scaled_rot_pivot(
      scaled_pos,scaled_size,p.rot_angle,p.rot_pivot,p.rot_offset
    );

    draw_texture_raw(handle,scaled_pos,scaled_size,picked_tint,uv_bounds,p.rot_angle,scaled_rot_pivot,
                     p.rot_axis);
  }

  return *this;
}

void Renderer::draw_texture_raw(GLuint handle,const Pos3f& pos,const Size2f& size,const Color4f& tint,
                                const Pos4f& uv_bounds,float rot_angle,const Pos3f& rot_pivot,
                                const Pos3f& rot_axis) {
  push_model_matrix();
  translate_model_matrix(rot_pivot);
  rotate_model_matrix(rot_angle,rot_axis);
  translate_model_matrix(-rot_pivot);
  update_model_matrix();

  draw_texture_raw(handle,pos,size,tint,uv_bounds);

  pop_model_matrix();
}

Renderer& Renderer::draw(const Sprite& sprite,const Pos3f& pos,const Size2f& size,const Color4f& tint) {
  return draw_texture_imp(sprite.tex_handle(),pos,sprite.size(),size,tint,sprite.tex_size(),
                          sprite.src_rect());
}

Renderer& Renderer::draw(const Sprite& sprite,const Pos3f& pos,const Color4f& tint) {
  return draw_texture_imp(sprite.tex_handle(),pos,sprite.size(),tint,sprite.tex_size(),sprite.src_rect());
}

Renderer& Renderer::draw(const Sprite& sprite,const Pos3f& pos,const DrawTextureParams& p) {
  return draw_texture_imp(sprite.tex_handle(),pos,sprite.size(),p,sprite.tex_size(),sprite.src_rect());
}

Renderer& Renderer::draw(const SpriteAtlas& atlas,const Pos2i& cell,const Pos3f& pos,const Size2f& size,
                         const Color4f& tint) {
  return draw_texture_imp(atlas.tex_handle(),pos,atlas.cell_size(),size,tint,atlas.tex_size(),
                          atlas.src_rect(cell));
}

Renderer& Renderer::draw(const SpriteAtlas& atlas,const Pos2i& cell,const Pos3f& pos,const Color4f& tint) {
  return draw_texture_imp(atlas.tex_handle(),pos,atlas.cell_size(),tint,atlas.tex_size(),
                          atlas.src_rect(cell));
}

Renderer& Renderer::draw(const SpriteAtlas& atlas,const Pos2i& cell,const Pos3f& pos,
                         const DrawTextureParams& p) {
  return draw_texture_imp(atlas.tex_handle(),pos,atlas.cell_size(),p,atlas.tex_size(),atlas.src_rect(cell));
}

Renderer& Renderer::draw(const SpriteAtlas& atlas,std::size_t index,const Pos3f& pos,const Size2f& size,
                         const Color4f& tint) {
  return draw_texture_imp(atlas.tex_handle(),pos,atlas.cell_size(),size,tint,atlas.tex_size(),
                          atlas.src_rect(index));
}

Renderer& Renderer::draw(const SpriteAtlas& atlas,std::size_t index,const Pos3f& pos,const Color4f& tint) {
  return draw_texture_imp(atlas.tex_handle(),pos,atlas.cell_size(),tint,atlas.tex_size(),
                          atlas.src_rect(index));
}

Renderer& Renderer::draw(const SpriteAtlas& atlas,std::size_t index,const Pos3f& pos,
                         const DrawTextureParams& p) {
  return draw_texture_imp(atlas.tex_handle(),pos,atlas.cell_size(),p,atlas.tex_size(),atlas.src_rect(index));
}

Renderer& Renderer::draw_text(const FontAtlasStyle& font,std::string_view text,const Pos3f& pos,
                              float font_size,const Color4f& font_color) {
  font_atlas_brush_
      .reset_params()
      .set_font_style(asset_man_,font)
      .set(pos,font_size,font_color)
      .print(text);

  return *this;
}

Renderer& Renderer::draw_text(const FontAtlasStyle& font,std::string_view text,const Pos3f& pos,
                              const Color4f& font_color) {
  font_atlas_brush_
      .reset_params()
      .set_font_style(asset_man_,font)
      .set(pos,font_color)
      .print(text);

  return *this;
}

Renderer& Renderer::draw_text(const FontAtlasStyle& font,std::string_view text,const Pos3f& pos,
                              const DrawTextParams& p) {
  font_atlas_brush_
      .reset_params()
      .set_font_style(asset_man_,font)
      .set(pos,p)
      .print(text);

  return *this;
}

Renderer& Renderer::draw_text(const FontAtlasStyle& font,char32_t rune,const Pos3f& pos,float font_size,
                              const Color4f& font_color) {
  font_atlas_brush_
      .reset_params()
      .set_font_style(asset_man_,font)
      .set(pos,font_size,font_color)
      .print(rune);

  return *this;
}

Renderer& Renderer::draw_text(const FontAtlasStyle& font,char32_t rune,const Pos3f& pos,
                              const Color4f& font_color) {
  font_atlas_brush_
      .reset_params()
      .set_font_style(asset_man_,font)
      .set(pos,font_color)
      .print(rune);

  return *this;
}

Renderer& Renderer::draw_text(const FontAtlasStyle& font,char32_t rune,const Pos3f& pos,
                              const DrawTextParams& p) {
  font_atlas_brush_
      .reset_params()
      .set_font_style(asset_man_,font)
      .set(pos,p)
      .print(rune);

  return *this;
}

Renderer& Renderer::draw_text(FontAtlas& font,std::string_view text,const Pos3f& pos,float font_size,
                              const Color4f& font_color) {
  font_atlas_brush_
      .reset_params()
      .set_font(font)
      .set(pos,font_size,font_color)
      .print(text);

  return *this;
}

Renderer& Renderer::draw_text(FontAtlas& font,std::string_view text,const Pos3f& pos,
                              const DrawTextParams& p) {
  font_atlas_brush_
      .reset_params()
      .set_font(font)
      .set(pos,p)
      .print(text);

  return *this;
}

Renderer& Renderer::draw_text(FontAtlas& font,char32_t rune,const Pos3f& pos,float font_size,
                              const Color4f& font_color) {
  font_atlas_brush_
      .reset_params()
      .set_font(font)
      .set(pos,font_size,font_color)
      .print(rune);

  return *this;
}

Renderer& Renderer::draw_text(FontAtlas& font,char32_t rune,const Pos3f& pos,const DrawTextParams& p) {
  font_atlas_brush_
      .reset_params()
      .set_font(font)
      .set(pos,p)
      .print(rune);

  return *this;
}

Renderer& Renderer::draw_rtext(const FontAtlasStyle& font,std::string_view rtext,const Pos3f& pos,
                               float font_size,const Color4f& font_color) {
  font_atlas_brush_
      .reset_params()
      .set_font_style(asset_man_,font)
      .set(pos,font_size,font_color)
      .print_rt(rtext);

  return *this;
}

Renderer& Renderer::draw_rtext(const FontAtlasStyle& font,std::string_view rtext,const Pos3f& pos,
                               const Color4f& font_color) {
  font_atlas_brush_
      .reset_params()
      .set_font_style(asset_man_,font)
      .set(pos,font_color)
      .print_rt(rtext);

  return *this;
}

Renderer& Renderer::draw_rtext(const FontAtlasStyle& font,std::string_view rtext,const Pos3f& pos,
                               const DrawTextParams& p) {
  font_atlas_brush_
      .reset_params()
      .set_font_style(asset_man_,font)
      .set(pos,p)
      .print_rt(rtext);

  return *this;
}

Renderer& Renderer::draw_rtext(FontAtlas& font,std::string_view rtext,const Pos3f& pos,float font_size,
                               const Color4f& font_color) {
  font_atlas_brush_
      .reset_params()
      .set_font(font)
      .set(pos,font_size,font_color)
      .print_rt(rtext);

  return *this;
}

Renderer& Renderer::draw_rtext(FontAtlas& font,std::string_view rtext,const Pos3f& pos,
                               const DrawTextParams& p) {
  font_atlas_brush_
      .reset_params()
      .set_font(font)
      .set(pos,p)
      .print_rt(rtext);

  return *this;
}

FontAtlasBrush Renderer::font_atlas_brush(const FontAtlasStyle& font,float font_size,
                                          const Color4f& font_color) {
  FontAtlasBrush brush{*this,asset_man_,font};
  brush.set(font_size,font_color);

  return brush;
}

FontAtlasBrush Renderer::font_atlas_brush(const FontAtlasStyle& font,const Pos3f& pos,float font_size,
                                          const Color4f& font_color) {
  FontAtlasBrush brush{*this,asset_man_,font};
  brush.set(pos,font_size,font_color);

  return brush;
}

FontAtlasBrush Renderer::font_atlas_brush(const FontAtlasStyle& font,const Pos3f& pos,
                                          const Color4f& font_color) {
  FontAtlasBrush brush{*this,asset_man_,font};
  brush.set(pos,font_color);

  return brush;
}

FontAtlasBrush Renderer::font_atlas_brush(const FontAtlasStyle& font,const Pos3f& pos,
                                          const DrawTextParams& p) {
  FontAtlasBrush brush{*this,asset_man_,font};
  brush.set(pos,p);

  return brush;
}

FontAtlasBrush Renderer::font_atlas_brush(FontAtlas& font,float font_size,const Color4f& font_color) {
  FontAtlasBrush brush{*this,font};
  brush.set(font_size,font_color);

  return brush;
}

FontAtlasBrush Renderer::font_atlas_brush(FontAtlas& font,const Pos3f& pos,float font_size,
                                          const Color4f& font_color) {
  FontAtlasBrush brush{*this,font};
  brush.set(pos,font_size,font_color);

  return brush;
}

FontAtlasBrush Renderer::font_atlas_brush(FontAtlas& font,const Pos3f& pos,const DrawTextParams& p) {
  FontAtlasBrush brush{*this,font};
  brush.set(pos,p);

  return brush;
}

void Renderer::rotate_model_matrix(float angle_degrees) {
  rotate_model_matrix(angle_degrees,DrawParams::kDefaultRotationAxis);
}

void Renderer::update_model_matrix() {}

Size2f Renderer::pick_size(const Size2f& size,const Size2f& custom_size) const {
  return (custom_size == SizeConsts::kUnset2f) ? size : custom_size;
}

Color4f Renderer::pick_color(const Color4f& color) const {
  return (color == ColorConsts::kUnset) ? color_ : color;
}

Pos3f Renderer::calc_scaled_pos(const Pos3f& pos) const {
  return Pos3f{
    .x = offset_.x + (pos.x * scale_.x),
    .y = offset_.y + (pos.y * scale_.y),
    .z = pos.z,
  };
}

Size2f Renderer::calc_scaled_size(const Size2f& size) const {
  return Size2f{
    .w = size.w * aspect_scale_,
    .h = size.h * aspect_scale_,
  };
}

Size2f Renderer::calc_scaled_size(const Size2f& size,float scale,const Size2f& scales) const {
  return calc_scaled_size(Size2f{
    .w = size.w * ((scales.w == 1.0f) ? scale : scales.w),
    .h = size.h * ((scales.h == 1.0f) ? scale : scales.h),
  });
}

Pos3f Renderer::calc_scaled_rot_pivot(const Pos3f& scaled_pos,const Size2f& scaled_size,float angle_degrees,
                                      const Size2f& pivot_ratio,const Pos3f& pivot_offset) const {
  if(angle_degrees == 0.0f) { return scaled_pos; }

  auto pivot = scaled_pos;

  if(pivot_offset == PosConsts::kUnset3f) {
    pivot.x += scaled_size.w * pivot_ratio.w;
    pivot.y += scaled_size.h * pivot_ratio.h;
  } else {
    pivot.x += pivot_offset.x * scale_.x;
    pivot.y += pivot_offset.y * scale_.y;
    pivot.z += pivot_offset.z;
  }

  return pivot;
}

Pos4f Renderer::calc_uv_bounds(const Size2f& tex_size,const Rect4f& src_rect,bool flip_w,bool flip_h) const {
  // Should never be 0, due to logic in Texture.
  assert(tex_size.w > 0.0f && tex_size.h > 0.0f);

  Pos4f uv_bounds{
    .x1 = src_rect.x() / tex_size.w,
    .y1 = src_rect.y() / tex_size.h,
    .x2 = (src_rect.x() + src_rect.w()) / tex_size.w,
    .y2 = (src_rect.y() + src_rect.h()) / tex_size.h,
  };

  if(flip_w) { std::swap(uv_bounds.x1,uv_bounds.x2); }
  if(flip_h) { std::swap(uv_bounds.y1,uv_bounds.y2); }

  return uv_bounds;
}

Pos4f Renderer::calc_uv_bounds(const Size2f& tex_size,const Rect4f& src_rect,float src_scale,
                               const Size2f& src_scales,const Rect4f& custom_src_rect,bool flip_w,
                               bool flip_h) const {
  if(custom_src_rect != RectConsts::kUnset4f) {
    return calc_uv_bounds(tex_size,custom_src_rect,flip_w,flip_h);
  }

  auto scaled_src_rect = src_rect;

  scaled_src_rect.w() *= (src_scales.w == 1.0f) ? src_scale : src_scales.w;
  scaled_src_rect.h() *= (src_scales.h == 1.0f) ? src_scale : src_scales.h;

  scaled_src_rect.x() += (src_rect.w() - scaled_src_rect.w()) * 0.5f;
  scaled_src_rect.y() += (src_rect.h() - scaled_src_rect.h()) * 0.5f;

  return calc_uv_bounds(tex_size,scaled_src_rect,flip_w,flip_h);
}

void Renderer::set_font_color(std::string name,const Color4f& color) {
  font_colors_.insert_or_assign(std::move(name),color);
}

const Viewport& Renderer::view() const { return view_; }

const Color4f& Renderer::clear_color() const { return clear_color_; }

const Color4f& Renderer::color() const { return color_; }

Color4f* Renderer::font_color(std::string_view name) {
  return const_cast<Color4f*>(std::as_const(*this).font_color(name));
}

const Color4f* Renderer::font_color(std::string_view name) const {
  if(name == "root") { return &color_; }

  const auto it = font_colors_.find(name);
  if(it == font_colors_.end()) [[unlikely]] { return nullptr; }

  return &it->second;
}

} // namespace cybel
