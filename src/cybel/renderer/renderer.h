/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_RENDERER_H_
#define CYBEL_RENDERER_RENDERER_H_

#include "cybel/global.h"

#include "cybel/assets/asset_man.h"
#include "cybel/assets/asset_types.h"
#include "cybel/core/string_map.h"
#include "cybel/gfx/color.h"
#include "cybel/gfx/font_atlas.h"
#include "cybel/gfx/sprite.h"
#include "cybel/gfx/sprite_atlas.h"
#include "cybel/gfx/texture.h"
#include "cybel/math/pos.h"
#include "cybel/math/rect.h"
#include "cybel/math/size.h"
#include "cybel/renderer/brushes/font_atlas_brush.h"
#include "cybel/renderer/cmds/quad_command.h"
#include "cybel/renderer/draw_params.h"
#include "cybel/renderer/gpu_context_key.h"
#include "cybel/renderer/viewport.h"
#include "cybel/wraps/opengl.h"

#include <cstddef>
#include <memory>
#include <utility>

namespace cybel {

/// When drawing textures, can use negative sizes to flip them,
/// without having to use DrawTextureParams.
///
/// For the Rich Text syntax, see FontAtlasBrush.
class Renderer {
public:
  static std::unique_ptr<Renderer> build(AssetMan& assets,const Size2i& size,const Size2i& target_size,
                                         const Color4f& clear_color);

  virtual ~Renderer() noexcept = default;

  Renderer(const Renderer& other) = delete;
  Renderer& operator=(const Renderer& other) = delete;

  Renderer(Renderer&& other) noexcept = delete;
  Renderer& operator=(Renderer&& other) noexcept = delete;

  virtual void on_gpu_context_loss(GpuContextKey);
  virtual void on_gpu_context_restore(GpuContextKey);
  virtual void on_gpu_gfx_reload(GpuContextKey);

  void sync_size();
  virtual void resize(const Size2i& size);
  void clear_view();

  virtual Renderer& begin_2d_scene() = 0;
  virtual Renderer& begin_3d_scene() = 0;

  Renderer& begin_auto_center_scale();
  Renderer& begin_auto_anchor_scale(const Pos2f& anchor);
  Renderer& begin_auto_scale();
  Renderer& end_scale();

  Renderer& begin_add_alpha_blend();
  Renderer& end_blend();

  virtual Renderer& begin_color(const Color4f& color);
  virtual Renderer& end_color();

  Renderer& begin_rotate(float angle_degrees,const Pos3f& axis = DrawParams::kDefaultRotationAxis);
  Renderer& begin_rotate(float angle_degrees,const Pos3f& pivot,
                         const Pos3f& axis = DrawParams::kDefaultRotationAxis);
  Renderer& end_rotate();

  Renderer& draw_quad(const Pos3f& pos,const Size2f& size,const Color4f& color = ColorConsts::kUnset);
  Renderer& draw_quad(const Pos3f& pos,const DrawQuadParams& p);

  Renderer& draw_texture(AssetIdLike auto id,const Pos3f& pos,const Size2f& size = SizeConsts::kUnset2f,
                         const Color4f& tint = ColorConsts::kUnset);
  Renderer& draw_texture(AssetIdLike auto id,const Pos3f& pos,const Color4f& tint);
  Renderer& draw_texture(AssetIdLike auto id,const Pos3f& pos,const DrawTextureParams& p);
  Renderer& draw(const Texture& texture,const Pos3f& pos,const Size2f& size = SizeConsts::kUnset2f,
                 const Color4f& tint = ColorConsts::kUnset);
  Renderer& draw(const Texture& texture,const Pos3f& pos,const Color4f& tint);
  Renderer& draw(const Texture& texture,const Pos3f& pos,const DrawTextureParams& p);

  Renderer& draw_sprite(AssetIdLike auto id,const Pos3f& pos,const Size2f& size = SizeConsts::kUnset2f,
                        const Color4f& tint = ColorConsts::kUnset);
  Renderer& draw_sprite(AssetIdLike auto id,const Pos3f& pos,const Color4f& tint);
  Renderer& draw_sprite(AssetIdLike auto id,const Pos3f& pos,const DrawTextureParams& p);
  Renderer& draw(const Sprite& sprite,const Pos3f& pos,const Size2f& size = SizeConsts::kUnset2f,
                 const Color4f& tint = ColorConsts::kUnset);
  Renderer& draw(const Sprite& sprite,const Pos3f& pos,const Color4f& tint);
  Renderer& draw(const Sprite& sprite,const Pos3f& pos,const DrawTextureParams& p);

  Renderer& draw_sprite_atlas(AssetIdLike auto id,const Pos2i& cell,const Pos3f& pos,
                              const Size2f& size = SizeConsts::kUnset2f,
                              const Color4f& tint = ColorConsts::kUnset);
  Renderer& draw_sprite_atlas(AssetIdLike auto id,const Pos2i& cell,const Pos3f& pos,const Color4f& tint);
  Renderer& draw_sprite_atlas(AssetIdLike auto id,const Pos2i& cell,const Pos3f& pos,
                              const DrawTextureParams& p);
  Renderer& draw_sprite_atlas(AssetIdLike auto id,std::size_t index,const Pos3f& pos,
                              const Size2f& size = SizeConsts::kUnset2f,
                              const Color4f& tint = ColorConsts::kUnset);
  Renderer& draw_sprite_atlas(AssetIdLike auto id,std::size_t index,const Pos3f& pos,const Color4f& tint);
  Renderer& draw_sprite_atlas(AssetIdLike auto id,std::size_t index,const Pos3f& pos,
                              const DrawTextureParams& p);
  Renderer& draw(const SpriteAtlas& atlas,const Pos2i& cell,const Pos3f& pos,
                 const Size2f& size = SizeConsts::kUnset2f,const Color4f& tint = ColorConsts::kUnset);
  Renderer& draw(const SpriteAtlas& atlas,const Pos2i& cell,const Pos3f& pos,const Color4f& tint);
  Renderer& draw(const SpriteAtlas& atlas,const Pos2i& cell,const Pos3f& pos,const DrawTextureParams& p);
  Renderer& draw(const SpriteAtlas& atlas,std::size_t index,const Pos3f& pos,
                 const Size2f& size = SizeConsts::kUnset2f,const Color4f& tint = ColorConsts::kUnset);
  Renderer& draw(const SpriteAtlas& atlas,std::size_t index,const Pos3f& pos,const Color4f& tint);
  Renderer& draw(const SpriteAtlas& atlas,std::size_t index,const Pos3f& pos,const DrawTextureParams& p);

  Renderer& draw_text(const FontAtlasStyle& font,std::string_view text,const Pos3f& pos,
                      float font_size = -1.0f,const Color4f& font_color = ColorConsts::kUnset);
  Renderer& draw_text(const FontAtlasStyle& font,std::string_view text,const Pos3f& pos,
                      const Color4f& font_color);
  Renderer& draw_text(const FontAtlasStyle& font,std::string_view text,const Pos3f& pos,
                      const DrawTextParams& p);
  Renderer& draw_text(const FontAtlasStyle& font,char32_t rune,const Pos3f& pos,float font_size = -1.0f,
                      const Color4f& font_color = ColorConsts::kUnset);
  Renderer& draw_text(const FontAtlasStyle& font,char32_t rune,const Pos3f& pos,const Color4f& font_color);
  Renderer& draw_text(const FontAtlasStyle& font,char32_t rune,const Pos3f& pos,const DrawTextParams& p);
  Renderer& draw_text(AssetIdLike auto font_atlas_id,std::string_view text,const Pos3f& pos,float font_size,
                      const Color4f& font_color = ColorConsts::kUnset);
  Renderer& draw_text(AssetIdLike auto font_atlas_id,std::string_view text,const Pos3f& pos,
                      const DrawTextParams& p);
  Renderer& draw_text(AssetIdLike auto font_atlas_id,char32_t rune,const Pos3f& pos,float font_size,
                      const Color4f& font_color = ColorConsts::kUnset);
  Renderer& draw_text(AssetIdLike auto font_atlas_id,char32_t rune,const Pos3f& pos,const DrawTextParams& p);
  Renderer& draw_text(FontAtlas& font,std::string_view text,const Pos3f& pos,float font_size,
                      const Color4f& font_color = ColorConsts::kUnset);
  Renderer& draw_text(FontAtlas& font,std::string_view text,const Pos3f& pos,const DrawTextParams& p);
  Renderer& draw_text(FontAtlas& font,char32_t rune,const Pos3f& pos,float font_size,
                      const Color4f& font_color = ColorConsts::kUnset);
  Renderer& draw_text(FontAtlas& font,char32_t rune,const Pos3f& pos,const DrawTextParams& p);

  Renderer& draw_rtext(const FontAtlasStyle& font,std::string_view rtext,const Pos3f& pos,
                       float font_size = -1.0f,const Color4f& font_color = ColorConsts::kUnset);
  Renderer& draw_rtext(const FontAtlasStyle& font,std::string_view rtext,const Pos3f& pos,
                       const Color4f& font_color);
  Renderer& draw_rtext(const FontAtlasStyle& font,std::string_view rtext,const Pos3f& pos,
                       const DrawTextParams& p);
  Renderer& draw_rtext(AssetIdLike auto font_atlas_id,std::string_view rtext,const Pos3f& pos,float font_size,
                       const Color4f& font_color = ColorConsts::kUnset);
  Renderer& draw_rtext(AssetIdLike auto font_atlas_id,std::string_view rtext,const Pos3f& pos,
                       const DrawTextParams& p);
  Renderer& draw_rtext(FontAtlas& font,std::string_view rtext,const Pos3f& pos,float font_size,
                       const Color4f& font_color = ColorConsts::kUnset);
  Renderer& draw_rtext(FontAtlas& font,std::string_view rtext,const Pos3f& pos,const DrawTextParams& p);

  FontAtlasBrush font_atlas_brush(const FontAtlasStyle& font,float font_size = -1.0f,
                                  const Color4f& font_color = ColorConsts::kUnset);
  FontAtlasBrush font_atlas_brush(const FontAtlasStyle& font,const Pos3f& pos,float font_size = -1.0f,
                                  const Color4f& font_color = ColorConsts::kUnset);
  FontAtlasBrush font_atlas_brush(const FontAtlasStyle& font,const Pos3f& pos,const Color4f& font_color);
  FontAtlasBrush font_atlas_brush(const FontAtlasStyle& font,const Pos3f& pos,const DrawTextParams& p);
  FontAtlasBrush font_atlas_brush(AssetIdLike auto font_atlas_id,float font_size,
                                  const Color4f& font_color = ColorConsts::kUnset);
  FontAtlasBrush font_atlas_brush(AssetIdLike auto font_atlas_id,const Pos3f& pos,float font_size,
                                  const Color4f& font_color = ColorConsts::kUnset);
  FontAtlasBrush font_atlas_brush(AssetIdLike auto font_atlas_id,const Pos3f& pos,const DrawTextParams& p);
  FontAtlasBrush font_atlas_brush(FontAtlas& font,float font_size,
                                  const Color4f& font_color = ColorConsts::kUnset);
  FontAtlasBrush font_atlas_brush(FontAtlas& font,const Pos3f& pos,float font_size,
                                  const Color4f& font_color = ColorConsts::kUnset);
  FontAtlasBrush font_atlas_brush(FontAtlas& font,const Pos3f& pos,const DrawTextParams& p);

  virtual void translate_model_matrix(const Pos3f& pos) = 0;
  void rotate_model_matrix(float angle_degrees);
  virtual void rotate_model_matrix(float angle_degrees,const Pos3f& axis) = 0;
  virtual void update_model_matrix();
  virtual void push_model_matrix() = 0;
  /// This should call update_model_matrix() automatically.
  virtual void pop_model_matrix() = 0;

  virtual GLuint gen_quad_commands(int count) = 0;
  virtual void delete_quad_commands(GLuint id,int count) = 0;
  virtual void compile_quad_command(GLuint id,int index,const QuadCommand& quad) = 0;
  virtual void draw_quad_command(GLuint id,int index) = 0;

  virtual void flush_draws() = 0;

  void set_font_color(std::string name,const Color4f& color);

  const Viewport& view() const;
  const Color4f& clear_color() const;
  const Color4f& color() const;

  Color4f* font_color(std::string_view name);
  const Color4f* font_color(std::string_view name) const;

protected:
  explicit Renderer(AssetMan& assets,const Size2i& size,const Size2i& target_size,const Color4f& clear_color);

  virtual void draw_quad_raw(const Pos3f& pos,const Size2f& size,const Color4f& color) = 0;
  void draw_quad_raw(const Pos3f& pos,const Size2f& size,const Color4f& color,float rot_angle,
                     const Pos3f& rot_pivot,const Pos3f& rot_axis);

  virtual void draw_texture_raw(GLuint handle,const Pos3f& pos,const Size2f& size,const Color4f& tint,
                                const Pos4f& uv_bounds) = 0;
  void draw_texture_raw(GLuint handle,const Pos3f& pos,const Size2f& size,const Color4f& tint,
                        const Pos4f& uv_bounds,float rot_angle,const Pos3f& rot_pivot,const Pos3f& rot_axis);

private:
  friend class FontAtlasBrush;

  struct BlendMode final {
    GLenum equation{};
    GLenum src_factor{};
    GLenum dest_factor{};

    bool operator==(const BlendMode& other) const = default;
  };

  static constexpr BlendMode kDefaultBlendMode{GL_FUNC_ADD,GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA};
  static constexpr BlendMode kAddAlphaBlendMode{GL_FUNC_ADD,GL_SRC_ALPHA,GL_ONE};

  AssetMan& asset_man_;

  Viewport view_{};
  Pos2f offset_{0.0f,0.0f};
  Pos2f scale_{1.0f,1.0f};
  float aspect_scale_ = 1.0f;

  Color4f clear_color_{};
  BlendMode blend_mode_{};
  Color4f color_ = ColorConsts::kWhite;

  // NOTE: `root` is reserved in font_color().
  StringHashMap<Color4f> font_colors_{
    {"black",ColorConsts::kBlack},
    {"blue",ColorConsts::kBlue},
    {"brown",ColorConsts::kBrown},
    {"copper",ColorConsts::kCopper},
    {"cyan",ColorConsts::kCyan},
    {"green",ColorConsts::kGreen},
    {"hotpink",ColorConsts::kHotPink},
    {"magenta",ColorConsts::kMagenta},
    {"pink",ColorConsts::kPink},
    {"purple",ColorConsts::kPurple},
    {"red",ColorConsts::kRed},
    {"white",ColorConsts::kWhite},
    {"yellow",ColorConsts::kYellow},
  };
  FontAtlasBrush font_atlas_brush_;

  void reinit_gpu();

  Renderer& begin_blend(const BlendMode& mode);
  /// Avoids virtual call in ctor.
  void set_blend(const BlendMode& mode);

  Renderer& draw_texture_imp(GLuint handle,const Pos3f& pos,const Size2f& size,const Size2f& custom_size,
                             const Color4f& tint,const Size2f& tex_size,const Rect4f& src_rect);
  Renderer& draw_texture_imp(GLuint handle,const Pos3f& pos,const Size2f& size,const Color4f& tint,
                             const Size2f& tex_size,const Rect4f& src_rect);
  Renderer& draw_texture_imp(GLuint handle,const Pos3f& pos,const Size2f& size,const DrawTextureParams& p,
                             const Size2f& tex_size,const Rect4f& src_rect);

  Size2f pick_size(const Size2f& size,const Size2f& custom_size) const;
  Color4f pick_color(const Color4f& color) const;

  Pos3f calc_scaled_pos(const Pos3f& pos) const;
  Size2f calc_scaled_size(const Size2f& size) const;
  Size2f calc_scaled_size(const Size2f& size,float scale,const Size2f& scales) const;
  Pos3f calc_scaled_rot_pivot(const Pos3f& scaled_pos,const Size2f& scaled_size,float angle_degrees,
                              const Size2f& pivot_ratio,const Pos3f& pivot_offset) const;
  Pos4f calc_uv_bounds(const Size2f& tex_size,const Rect4f& src_rect,bool flip_w,bool flip_h) const;
  Pos4f calc_uv_bounds(const Size2f& tex_size,const Rect4f& src_rect,float src_scale,const Size2f& src_scales,
                       const Rect4f& custom_src_rect,bool flip_w,bool flip_h) const;
};

Renderer& Renderer::draw_texture(AssetIdLike auto id,const Pos3f& pos,const Size2f& size,
                                 const Color4f& tint) {
  return draw(asset_man_.texture(id),pos,size,tint);
}

Renderer& Renderer::draw_texture(AssetIdLike auto id,const Pos3f& pos,const Color4f& tint) {
  return draw(asset_man_.texture(id),pos,tint);
}

Renderer& Renderer::draw_texture(AssetIdLike auto id,const Pos3f& pos,const DrawTextureParams& p) {
  return draw(asset_man_.texture(id),pos,p);
}

Renderer& Renderer::draw_sprite(AssetIdLike auto id,const Pos3f& pos,const Size2f& size,const Color4f& tint) {
  return draw(asset_man_.sprite(id),pos,size,tint);
}

Renderer& Renderer::draw_sprite(AssetIdLike auto id,const Pos3f& pos,const Color4f& tint) {
  return draw(asset_man_.sprite(id),pos,tint);
}

Renderer& Renderer::draw_sprite(AssetIdLike auto id,const Pos3f& pos,const DrawTextureParams& p) {
  return draw(asset_man_.sprite(id),pos,p);
}

Renderer& Renderer::draw_sprite_atlas(AssetIdLike auto id,const Pos2i& cell,const Pos3f& pos,
                                      const Size2f& size,const Color4f& tint) {
  return draw(asset_man_.sprite_atlas(id),cell,pos,size,tint);
}

Renderer& Renderer::draw_sprite_atlas(AssetIdLike auto id,const Pos2i& cell,const Pos3f& pos,
                                      const Color4f& tint) {
  return draw(asset_man_.sprite_atlas(id),cell,pos,tint);
}

Renderer& Renderer::draw_sprite_atlas(AssetIdLike auto id,const Pos2i& cell,const Pos3f& pos,
                                      const DrawTextureParams& p) {
  return draw(asset_man_.sprite_atlas(id),cell,pos,p);
}

Renderer& Renderer::draw_sprite_atlas(AssetIdLike auto id,std::size_t index,const Pos3f& pos,
                                      const Size2f& size,const Color4f& tint) {
  return draw(asset_man_.sprite_atlas(id),index,pos,size,tint);
}

Renderer& Renderer::draw_sprite_atlas(AssetIdLike auto id,std::size_t index,const Pos3f& pos,
                                      const Color4f& tint) {
  return draw(asset_man_.sprite_atlas(id),index,pos,tint);
}

Renderer& Renderer::draw_sprite_atlas(AssetIdLike auto id,std::size_t index,const Pos3f& pos,
                                      const DrawTextureParams& p) {
  return draw(asset_man_.sprite_atlas(id),index,pos,p);
}

Renderer& Renderer::draw_text(AssetIdLike auto font_atlas_id,std::string_view text,const Pos3f& pos,
                              float font_size,const Color4f& font_color) {
  return draw_text(asset_man_.font_atlas(font_atlas_id),text,pos,font_size,font_color);
}

Renderer& Renderer::draw_text(AssetIdLike auto font_atlas_id,std::string_view text,const Pos3f& pos,
                              const DrawTextParams& p) {
  return draw_text(asset_man_.font_atlas(font_atlas_id),text,pos,p);
}

Renderer& Renderer::draw_text(AssetIdLike auto font_atlas_id,char32_t rune,const Pos3f& pos,float font_size,
                              const Color4f& font_color) {
  return draw_text(asset_man_.font_atlas(font_atlas_id),rune,pos,font_size,font_color);
}

Renderer& Renderer::draw_text(AssetIdLike auto font_atlas_id,char32_t rune,const Pos3f& pos,
                              const DrawTextParams& p) {
  return draw_text(asset_man_.font_atlas(font_atlas_id),rune,pos,p);
}

Renderer& Renderer::draw_rtext(AssetIdLike auto font_atlas_id,std::string_view rtext,const Pos3f& pos,
                               float font_size,const Color4f& font_color) {
  return draw_rtext(asset_man_.font_atlas(font_atlas_id),rtext,pos,font_size,font_color);
}

Renderer& Renderer::draw_rtext(AssetIdLike auto font_atlas_id,std::string_view rtext,const Pos3f& pos,
                               const DrawTextParams& p) {
  return draw_rtext(asset_man_.font_atlas(font_atlas_id),rtext,pos,p);
}

FontAtlasBrush Renderer::font_atlas_brush(AssetIdLike auto font_atlas_id,float font_size,
                                          const Color4f& font_color) {
  return font_atlas_brush(asset_man_.font_atlas(font_atlas_id),font_size,font_color);
}

FontAtlasBrush Renderer::font_atlas_brush(AssetIdLike auto font_atlas_id,const Pos3f& pos,float font_size,
                                          const Color4f& font_color) {
  return font_atlas_brush(asset_man_.font_atlas(font_atlas_id),pos,font_size,font_color);
}

FontAtlasBrush Renderer::font_atlas_brush(AssetIdLike auto font_atlas_id,const Pos3f& pos,
                                          const DrawTextParams& p) {
  return font_atlas_brush(asset_man_.font_atlas(font_atlas_id),pos,p);
}

} // namespace cybel
#endif
