/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "font_atlas_brush.h"

#include "cybel/renderer/brushes/rich_text_parser.h"
#include "cybel/renderer/renderer.h"
#include "cybel/text/rune_view.h"

#include <tuple>

namespace cybel {

FontAtlasBrush::FontAtlasBrush(Renderer& ren,AssetMan& assets,const FontAtlasStyle& font)
  : FontAtlasBrush{ren,assets.font_atlas(font.id)} {
  set_params(font);
}

FontAtlasBrush::FontAtlasBrush(Renderer& ren,FontAtlas& font)
  : ren_ref_{ren},
    font_ref_{font} {}

FontAtlasBrush& FontAtlasBrush::puts(std::string_view text) {
  return print_imp(text,true);
}

FontAtlasBrush& FontAtlasBrush::puts(std::string_view text,const PrintParams& pp) {
  return set_params(pp).puts(text);
}

FontAtlasBrush& FontAtlasBrush::puts(char32_t rune) {
  return print_imp(rune,true);
}

FontAtlasBrush& FontAtlasBrush::puts(char32_t rune,const PrintParams& pp) {
  return set_params(pp).puts(rune);
}

FontAtlasBrush& FontAtlasBrush::puts() {
  return puts_n(1);
}

FontAtlasBrush& FontAtlasBrush::puts_n(int line_count) {
  const auto rune_size = calc_scaled_rune_size();
  const auto font_spacing = pick_font_spacing();

  pos.x = init_pos.x;
  pos.y += static_cast<float>(line_count) * (rune_size.h + (font_spacing.h * 2));

  return *this;
}

FontAtlasBrush& FontAtlasBrush::puts_rt(std::string_view rtext) {
  return print_rt_imp(rtext,true);
}

FontAtlasBrush& FontAtlasBrush::puts_rt(std::string_view rtext,const PrintParams& pp) {
  return set_params(pp).puts_rt(rtext);
}

FontAtlasBrush& FontAtlasBrush::print(std::string_view text) {
  return print_imp(text,false);
}

FontAtlasBrush& FontAtlasBrush::print(std::string_view text,const PrintParams& pp) {
  return set_params(pp).print(text);
}

FontAtlasBrush& FontAtlasBrush::print(char32_t rune) {
  return print_imp(rune,false);
}

FontAtlasBrush& FontAtlasBrush::print(char32_t rune,const PrintParams& pp) {
  return set_params(pp).print(rune);
}

FontAtlasBrush& FontAtlasBrush::print() {
  return print_n(1);
}

FontAtlasBrush& FontAtlasBrush::print_n(int space_count) {
  const auto rune_size = calc_scaled_rune_size();
  const auto font_spacing = pick_font_spacing();

  pos.x += static_cast<float>(space_count) * (rune_size.w + (font_spacing.w * 2));

  return *this;
}

FontAtlasBrush& FontAtlasBrush::print_rt(std::string_view rtext) {
  return print_rt_imp(rtext,false);
}

FontAtlasBrush& FontAtlasBrush::print_rt(std::string_view rtext,const PrintParams& pp) {
  return set_params(pp).print_rt(rtext);
}

FontAtlasBrush& FontAtlasBrush::print_imp(std::string_view text,bool is_puts) {
  if(text.empty()) {
    if(is_puts) { return puts(); }
    return *this;
  }

  const bool has_rot = (p.rot_angle != 0.0f);
  const bool has_bg_color = (p.bg_color.a != 0.0f);
  const auto rune_size = calc_scaled_rune_size();
  const auto font_spacing = pick_font_spacing();

  if(has_rot || has_bg_color) {
    const auto full_size = calc_full_size(text,rune_size,font_spacing);

    begin_print_rot_and_bg(has_rot,has_bg_color,full_size);
  }

  const Pos2f pos_inc{
    .x = rune_size.w + font_spacing.w,
    .y = rune_size.h + (font_spacing.h * 2),
  };
  const auto font_color = ren().pick_color(p.font_color);

  pos.y += font_spacing.h;

  for(const auto& r : RuneView{text}) {
    if(r.rune == '\n') {
      pos.x = init_pos.x;
      pos.y += pos_inc.y;
    } else {
      pos.x += font_spacing.w;
      ren().draw_texture_imp(font().tex_handle(),pos,rune_size,font_color,font().tex_size(),
                             font().rune_src_rect(r.rune));
      pos.x += pos_inc.x;
    }
  }

  pos.y -= font_spacing.h;

  if(is_puts) {
    pos.x = init_pos.x;
    pos.y += pos_inc.y;
  }
  if(has_rot) {
    end_print_rot();
  }

  return *this;
}

FontAtlasBrush& FontAtlasBrush::print_imp(char32_t rune,bool is_puts) {
  const bool has_rot = (p.rot_angle != 0.0f);
  const bool has_bg_color = (p.bg_color.a != 0.0f);
  const auto rune_size = calc_scaled_rune_size();
  const auto font_spacing = pick_font_spacing();

  if(has_rot || has_bg_color) {
    const auto full_size = calc_full_size(Size2i{1,1},rune_size,font_spacing);

    begin_print_rot_and_bg(has_rot,has_bg_color,full_size);
  }

  ren().draw_texture_imp(font().tex_handle(),Pos3f{pos.x + font_spacing.w,pos.y + font_spacing.h},
                         rune_size,p.font_color,font().tex_size(),font().rune_src_rect(rune));

  if(has_rot) {
    end_print_rot();
  }
  if(is_puts) {
    pos.x = init_pos.x;
    pos.y += rune_size.h + (font_spacing.h * 2);
  } else {
    pos.x += rune_size.w + (font_spacing.w * 2);
  }

  return *this;
}

FontAtlasBrush& FontAtlasBrush::print_rt_imp(std::string_view rtext,bool is_puts) {
  if(rtext.empty()) {
    if(is_puts) { return puts(); }
    return *this;
  }

  const bool has_rot = (p.rot_angle != 0.0f);
  const bool has_bg_color = (p.bg_color.a != 0.0f);
  bool has_inline_bgs = true;
  const auto rune_size = calc_scaled_rune_size();
  const auto font_spacing = pick_font_spacing();

  if(has_rot || has_bg_color) {
    Size2i grid_size{};
    std::tie(grid_size,has_inline_bgs) = calc_grid_size_rt_imp(rtext);
    const auto full_size = calc_full_size(grid_size,rune_size,font_spacing);

    begin_print_rot_and_bg(has_rot,has_bg_color,full_size);
  }
  if(has_inline_bgs) {
    print_rt_imp_inline_bgs(rtext,rune_size,font_spacing);
  }

  print_rt_imp_runes(rtext,rune_size,font_spacing,is_puts);

  if(has_rot) {
    end_print_rot();
  }

  return *this;
}

void FontAtlasBrush::print_rt_imp_inline_bgs(std::string_view rtext,const Size2f& rune_size,
                                             const Size2f& font_spacing) {
  auto bg_pos = pos;
  auto bg_pos_x_begin = bg_pos.x;
  const Size2f cell_size{
    .w = rune_size.w + (font_spacing.w * 2),
    .h = rune_size.h + (font_spacing.h * 2),
  };

  color_stack_.reset(ColorConsts::kUnset);

  const auto flush_draw_inline_bg = [this,&bg_pos,&bg_pos_x_begin,&cell_size] {
    if(color_stack_.top().a != 0.0f && bg_pos.x > bg_pos_x_begin) {
      ren().draw_quad(Pos3f{bg_pos_x_begin,bg_pos.y},Size2f{bg_pos.x - bg_pos_x_begin,cell_size.h},
                      color_stack_.top());
    }
  };

  for(RichTextParser parser{rtext}; parser.next_token();) {
    switch(parser.token()) {
      case RichTextToken::kRune: {
        if(parser.rune() == '\n') {
          flush_draw_inline_bg();

          bg_pos.x = init_pos.x;
          bg_pos.y += cell_size.h;
          bg_pos_x_begin = bg_pos.x;
        } else {
          bg_pos.x += cell_size.w;
        }
      } break;

      case RichTextToken::kStyleBegin: {
        const auto bg_color = parser.parse_bg_color(ren(),color_stack_.top());

        if(bg_color != color_stack_.top()) {
          flush_draw_inline_bg();
          bg_pos_x_begin = bg_pos.x;
        }

        color_stack_.push(bg_color);
      } break;

      case RichTextToken::kStyleEnd: {
        if(color_stack_.top() != color_stack_.peek()) {
          flush_draw_inline_bg();
          bg_pos_x_begin = bg_pos.x;
        }

        color_stack_.pop(); // Safe even if empty.
      } break;
    }
  }

  flush_draw_inline_bg();
}

void FontAtlasBrush::print_rt_imp_runes(std::string_view rtext,const Size2f& rune_size,
                                        const Size2f& font_spacing,bool is_puts) {
  const Pos2f pos_inc{
    .x = rune_size.w + font_spacing.w,
    .y = rune_size.h + (font_spacing.h * 2),
  };

  pos.y += font_spacing.h;
  color_stack_.reset(ren().pick_color(p.font_color));

  for(RichTextParser parser{rtext}; parser.next_token();) {
    switch(parser.token()) {
      case RichTextToken::kRune: {
        if(parser.rune() == '\n') {
          pos.x = init_pos.x;
          pos.y += pos_inc.y;
        } else {
          pos.x += font_spacing.w;
          ren().draw_texture_imp(font().tex_handle(),pos,rune_size,color_stack_.top(),font().tex_size(),
                                 font().rune_src_rect(parser.rune()));
          pos.x += pos_inc.x;
        }
      } break;

      case RichTextToken::kStyleBegin: {
        auto color = parser.parse_color(ren(),color_stack_.top());

        color_stack_.push(color);
      } break;

      case RichTextToken::kStyleEnd:
        color_stack_.pop(); // Safe even if empty.
        break;
    }
  }

  pos.y -= font_spacing.h;

  if(is_puts) {
    pos.x = init_pos.x;
    pos.y += pos_inc.y;
  }
}

void FontAtlasBrush::begin_print_rot_and_bg(bool has_rot,bool has_bg_color,const Size2f& full_size) {
  if(has_rot) {
    auto pivot = pos;

    if(p.rot_offset == PosConsts::kUnset3f) {
      pivot.x += full_size.w * p.rot_pivot.w;
      pivot.y += full_size.h * p.rot_pivot.h;
    } else {
      pivot.x += p.rot_offset.x;
      pivot.y += p.rot_offset.y;
      pivot.z += p.rot_offset.z;
    }

    ren().begin_rotate(p.rot_angle,pivot,p.rot_axis);
  }
  if(has_bg_color) {
    ren().draw_quad(pos,full_size,p.bg_color);
  }
}

void FontAtlasBrush::end_print_rot() {
  ren().end_rotate();
}

FontAtlasBrush& FontAtlasBrush::draw_bg(const Color4f& bg_color,std::string_view text) {
  return draw_bg(bg_color,calc_grid_size(text));
}

FontAtlasBrush& FontAtlasBrush::draw_bg(const Color4f& bg_color,const Size2i& grid_size) {
  const auto full_size = calc_full_size(grid_size);

  if(p.rot_angle == 0.0f) {
    ren().draw_quad(pos,full_size,bg_color);
  } else {
    ren().draw_quad(pos,{
      .size = full_size,
      .color = bg_color,

      .rot_angle = p.rot_angle,
      .rot_pivot = p.rot_pivot,
      .rot_offset = p.rot_offset,
      .rot_axis = p.rot_axis,
    });
  }

  return *this;
}

FontAtlasBrush& FontAtlasBrush::draw_bg_rt(const Color4f& bg_color,std::string_view rtext) {
  return draw_bg(bg_color,calc_grid_size_rt(rtext));
}

Size2f FontAtlasBrush::calc_full_size(std::string_view text) const {
  return calc_full_size(text,calc_scaled_rune_size(),pick_font_spacing());
}

Size2f FontAtlasBrush::calc_full_size(std::string_view text,AssetMan& assets,const FontAtlasStyle& font,
                                      const DrawTextParams& p) {
  return calc_full_size(text,calc_scaled_rune_size(assets,font,p),pick_font_spacing(font,p.font_spacing));
}

Size2f FontAtlasBrush::calc_full_size(std::string_view text,const FontAtlas& font,const DrawTextParams& p) {
  return calc_full_size(text,calc_scaled_rune_size(font,p),pick_font_spacing(p.font_spacing));
}

Size2f FontAtlasBrush::calc_full_size(std::string_view text,const Size2f& scaled_rune_size,
                                      const Size2f& font_spacing) {
  return calc_full_size(calc_grid_size(text),scaled_rune_size,font_spacing);
}

Size2f FontAtlasBrush::calc_full_size(const Size2i& grid_size) const {
  return calc_full_size(grid_size,calc_scaled_rune_size(),pick_font_spacing());
}

Size2f FontAtlasBrush::calc_full_size(const Size2i& grid_size,AssetMan& assets,const FontAtlasStyle& font,
                                      const DrawTextParams& p) {
  return calc_full_size(grid_size,calc_scaled_rune_size(assets,font,p),
                        pick_font_spacing(font,p.font_spacing));
}

Size2f FontAtlasBrush::calc_full_size(const Size2i& grid_size,const FontAtlas& font,const DrawTextParams& p) {
  return calc_full_size(grid_size,calc_scaled_rune_size(font,p),pick_font_spacing(p.font_spacing));
}

Size2f FontAtlasBrush::calc_full_size(const Size2i& grid_size,const Size2f& scaled_rune_size,
                                      const Size2f& font_spacing) {
  return Size2f{
    .w = static_cast<float>(grid_size.w) * (scaled_rune_size.w + (font_spacing.w * 2)),
    .h = static_cast<float>(grid_size.h) * (scaled_rune_size.h + (font_spacing.h * 2)),
  };
}

Size2f FontAtlasBrush::calc_full_size_rt(std::string_view rtext) const {
  return calc_full_size_rt(rtext,calc_scaled_rune_size(),pick_font_spacing());
}

Size2f FontAtlasBrush::calc_full_size_rt(std::string_view rtext,AssetMan& assets,const FontAtlasStyle& font,
                                         const DrawTextParams& p) {
  return calc_full_size_rt(rtext,calc_scaled_rune_size(assets,font,p),pick_font_spacing(font,p.font_spacing));
}

Size2f FontAtlasBrush::calc_full_size_rt(std::string_view rtext,const FontAtlas& font,
                                         const DrawTextParams& p) {
  return calc_full_size_rt(rtext,calc_scaled_rune_size(font,p),pick_font_spacing(p.font_spacing));
}

Size2f FontAtlasBrush::calc_full_size_rt(std::string_view rtext,const Size2f& scaled_rune_size,
                                         const Size2f& font_spacing) {
  return calc_full_size(calc_grid_size_rt(rtext),scaled_rune_size,font_spacing);
}

Size2i FontAtlasBrush::calc_grid_size(std::string_view text) {
  Size2i grid_size{};
  int col_count{};

  for(const auto& r : RuneView{text}) {
    if(r.rune == '\n') {
      if(col_count > grid_size.w) { grid_size.w = col_count; }
      col_count = 0;

      ++grid_size.h;
    } else {
      ++col_count;
    }
  }

  if(col_count > 0) {
    if(col_count > grid_size.w) { grid_size.w = col_count; }

    ++grid_size.h;
  }

  return grid_size;
}

Size2i FontAtlasBrush::calc_grid_size_rt(std::string_view rtext) {
  return calc_grid_size_rt_imp(rtext).first;
}

std::pair<Size2i,bool> FontAtlasBrush::calc_grid_size_rt_imp(std::string_view rtext) {
  Size2i grid_size{};
  int col_count{};
  bool has_inline_bgs = false;

  for(RichTextParser parser{rtext}; parser.next_token();) {
    switch(parser.token()) {
      case RichTextToken::kRune: {
        if(parser.rune() == '\n') {
          if(col_count > grid_size.w) { grid_size.w = col_count; }
          col_count = 0;

          ++grid_size.h;
        } else {
          ++col_count;
        }
      } break;

      case RichTextToken::kStyleBegin:
        if(parser.has_bg_color()) {
          has_inline_bgs = true;
        }
        break;

      case RichTextToken::kStyleEnd:
        break;
    }
  }

  if(col_count > 0) {
    if(col_count > grid_size.w) { grid_size.w = col_count; }

    ++grid_size.h;
  }

  return std::make_pair(grid_size,has_inline_bgs);
}

Size2f FontAtlasBrush::calc_scaled_rune_size() const {
  return calc_scaled_rune_size(font(),p);
}

Size2f FontAtlasBrush::calc_scaled_rune_size(AssetMan& assets,const FontAtlasStyle& font,DrawTextParams p) {
  if(p.rune_size == SizeConsts::kUnset2f) {
    p.rune_size = font.rune_size;
  }
  if(p.font_size == -1.0f) {
    p.font_size = font.font_size;
  }

  return calc_scaled_rune_size(assets.font_atlas(font.id),p);
}

Size2f FontAtlasBrush::calc_scaled_rune_size(const FontAtlas& font,const DrawTextParams& p) {
  return calc_scaled_rune_size(font.cell_size(),p);
}

Size2f FontAtlasBrush::calc_scaled_rune_size(const Size2f& rune_size,const DrawTextParams& p) {
  auto scaled_rune_size = (p.rune_size == SizeConsts::kUnset2f) ? rune_size : p.rune_size;
  float scale = 0.0f;

  if(p.rune_scale == 1.0f) {
    if(scaled_rune_size.h != 0.0f) [[likely]] {
      const auto font_size = (p.font_size != -1.0f) ? p.font_size : DrawParams::kDefaultFontSize;
      scale = font_size / scaled_rune_size.h;
    }
  } else {
    scale = p.rune_scale;
  }

  scaled_rune_size.w *= (p.rune_scales.w == 1.0f) ? scale : p.rune_scales.w;
  scaled_rune_size.h *= (p.rune_scales.h == 1.0f) ? scale : p.rune_scales.h;

  return scaled_rune_size;
}

Size2f FontAtlasBrush::pick_font_spacing() const {
  return pick_font_spacing(p.font_spacing);
}

Size2f FontAtlasBrush::pick_font_spacing(const FontAtlasStyle& font,const Size2f& custom_font_spacing) {
  return (custom_font_spacing == SizeConsts::kUnset2f) ? font.font_spacing : custom_font_spacing;
}

Size2f FontAtlasBrush::pick_font_spacing(const Size2f& custom_font_spacing) {
  return (custom_font_spacing == SizeConsts::kUnset2f) ? Size2f{} : custom_font_spacing;
}

FontAtlasBrush& FontAtlasBrush::reset_params() {
  p = {};

  return *this;
}

FontAtlasBrush& FontAtlasBrush::set(float font_size,const Color4f& font_color) {
  if(font_size != -1.0f) {
    p.font_size = font_size;
  }
  if(font_color != ColorConsts::kUnset) {
    p.font_color = font_color;
  }

  return *this;
}

FontAtlasBrush& FontAtlasBrush::set(const Pos3f& pos,float font_size,const Color4f& font_color) {
  set_pos(pos);

  if(font_size != -1.0f) {
    p.font_size = font_size;
  }
  if(font_color != ColorConsts::kUnset) {
    p.font_color = font_color;
  }

  return *this;
}

FontAtlasBrush& FontAtlasBrush::set(const Pos3f& pos,const Color4f& font_color) {
  set_pos(pos);

  if(font_color != ColorConsts::kUnset) {
    p.font_color = font_color;
  }

  return *this;
}

FontAtlasBrush& FontAtlasBrush::set(const Pos3f& pos,const DrawTextParams& p_p) {
  set_pos(pos);

  if(p_p.font_size != -1.0f) {
    p.font_size = p_p.font_size;
  }
  if(p_p.font_spacing != SizeConsts::kUnset2f) {
    p.font_spacing = p_p.font_spacing;
  }
  if(p_p.font_color != ColorConsts::kUnset) {
    p.font_color = p_p.font_color;
  }
  if(p_p.bg_color != ColorConsts::kUnset) {
    p.bg_color = p_p.bg_color;
  }

  if(p_p.rune_size != SizeConsts::kUnset2f) {
    p.rune_size = p_p.rune_size;
  }
  if(p_p.rune_scale != 1.0f) {
    p.rune_scale = p_p.rune_scale;
  }
  if(p_p.rune_scales != SizeConsts::kUnset2f) {
    p.rune_scales = p_p.rune_scales;
  }

  if(p_p.rot_angle != 0.0f) {
    p.rot_angle = p_p.rot_angle;
  }
  if(p_p.rot_pivot != DrawParams::kDefaultRotationPivot) {
    p.rot_pivot = p_p.rot_pivot;
  }
  if(p_p.rot_offset != PosConsts::kUnset3f) {
    p.rot_offset = p_p.rot_offset;
  }
  if(p_p.rot_axis != DrawParams::kDefaultRotationAxis) {
    p.rot_axis = p_p.rot_axis;
  }

  return *this;
}

FontAtlasBrush& FontAtlasBrush::set_font_style(AssetMan& assets,const FontAtlasStyle& font) {
  font_ref_ = assets.font_atlas(font.id);

  return set_params(font);
}

FontAtlasBrush& FontAtlasBrush::set_font(FontAtlas& font) {
  font_ref_ = font;

  return *this;
}

FontAtlasBrush& FontAtlasBrush::set_pos(const Pos3f& p_pos) {
  init_pos = p_pos;
  pos = p_pos;

  return *this;
}

FontAtlasBrush& FontAtlasBrush::set_params(const FontAtlasStyle& font) {
  p.rune_size = font.rune_size;

  p.font_size = font.font_size;
  p.font_spacing = font.font_spacing;
  p.font_color = font.font_color;
  p.bg_color = font.bg_color;

  return *this;
}

FontAtlasBrush& FontAtlasBrush::set_params(const PrintParams& pp) {
  if(pp.pos != PosConsts::kUnset3f) {
    set_pos(pp.pos);
  }
  if(pp.font_size != -1.0f) {
    p.font_size = pp.font_size;
  }
  if(pp.font_color != ColorConsts::kUnset) {
    p.font_color = pp.font_color;
  }

  return *this;
}

Renderer& FontAtlasBrush::ren() const { return ren_ref_.get(); }

FontAtlas& FontAtlasBrush::font() const { return font_ref_.get(); }

} // namespace cybel
