/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_BRUSHES_FONT_ATLAS_BRUSH_H_
#define CYBEL_RENDERER_BRUSHES_FONT_ATLAS_BRUSH_H_

#include "cybel/global.h"

#include "cybel/assets/asset_man.h"
#include "cybel/assets/asset_types.h"
#include "cybel/gfx/color.h"
#include "cybel/gfx/font_atlas.h"
#include "cybel/math/pos.h"
#include "cybel/math/size.h"
#include "cybel/renderer/brushes/color_stack.h"
#include "cybel/renderer/draw_params.h"
#include "cybel/text/text_util.h"

#include <functional>
#include <string_view>
#include <type_traits>
#include <utility>

namespace cybel {

class Renderer;

/// For Rich Text, the style tags `[[<style> <text>]]` were inspired by C++11 attributes,
/// and the escapes `^^` were inspired by Cybel's ears.
///
/// Example Rich Text code:
/// @code
///   ren.begin_color(ColorConsts::kBrown); // Root color.
///
///   brush.print_rt(
///     // Nesting colors.
///     "Brown! [[red Red! [[green Green!]] Red again!]] Brown again!\n"
///
///     // Explicit Root color.
///     "[[blue Blue! [[root Brown!]] Blue again!]]\n"
///
///     // Hex colors.
///     "[[#c7be1e Cybel color!]] [[#c7be1e77 Cybel color w/ alpha!]]\n"
///
///     // Background colors.
///     "[[red/green Red text w/ Green BG!]]\n"
///     "[[/green Green BG only!]]\n"
///
///     // Escape tags with `^` (Cybel ear).
///     // => (blue)[This] [[is]] escaped!
///     "[[blue [This] ^[[is^]] escaped!]]\n"
///
///     // Escape `^` next to a tag or itself with double `^^` (Cybel ears).
///     // => ^ ^^ ^(blue) ^ ^^ ^
///     "^ ^^^^ ^^[[blue  ^ ^^^^ ^^]]\n"
///   );
/// @endcode
///
/// Brushfire Fairytales.
class FontAtlasBrush final {
public:
  struct PrintParams final {
    Pos3f pos = PosConsts::kUnset3f;
    float font_size = -1.0f;
    Color4f font_color = ColorConsts::kUnset;
  };

  Pos3f init_pos{};
  Pos3f pos{};
  DrawTextParams p{};

  explicit FontAtlasBrush(Renderer& ren,AssetMan& assets,const FontAtlasStyle& font);
  explicit FontAtlasBrush(Renderer& ren,FontAtlas& font);

  FontAtlasBrush& puts(std::string_view text);
  FontAtlasBrush& puts(std::string_view text,const PrintParams& pp);
  template <typename... Args>
  FontAtlasBrush& puts(std::format_string<Args...> fmt_text,Args&&... args);
  template <typename... Args>
  FontAtlasBrush& puts(const PrintParams& pp,std::format_string<Args...> fmt_text,Args&&... args);
  FontAtlasBrush& puts(char32_t rune);
  FontAtlasBrush& puts(char32_t rune,const PrintParams& pp);
  FontAtlasBrush& puts();
  FontAtlasBrush& puts_n(int line_count);
  FontAtlasBrush& puts_rt(std::string_view rtext);
  FontAtlasBrush& puts_rt(std::string_view rtext,const PrintParams& pp);
  template <typename... Args>
  FontAtlasBrush& puts_rt(std::format_string<Args...> fmt_rtext,Args&&... args);
  template <typename... Args>
  FontAtlasBrush& puts_rt(const PrintParams& pp,std::format_string<Args...> fmt_rtext,Args&&... args);

  FontAtlasBrush& print(std::string_view text);
  FontAtlasBrush& print(std::string_view text,const PrintParams& pp);
  template <typename... Args>
  FontAtlasBrush& print(std::format_string<Args...> fmt_text,Args&&... args);
  template <typename... Args>
  FontAtlasBrush& print(const PrintParams& pp,std::format_string<Args...> fmt_text,Args&&... args);
  FontAtlasBrush& print(char32_t rune);
  FontAtlasBrush& print(char32_t rune,const PrintParams& pp);
  FontAtlasBrush& print();
  FontAtlasBrush& print_n(int space_count);
  FontAtlasBrush& print_rt(std::string_view rtext);
  FontAtlasBrush& print_rt(std::string_view rtext,const PrintParams& pp);
  template <typename... Args>
  FontAtlasBrush& print_rt(std::format_string<Args...> fmt_rtext,Args&&... args);
  template <typename... Args>
  FontAtlasBrush& print_rt(const PrintParams& pp,std::format_string<Args...> fmt_rtext,Args&&... args);

  FontAtlasBrush& draw_bg(const Color4f& bg_color,std::string_view text);
  FontAtlasBrush& draw_bg(const Color4f& bg_color,const Size2i& grid_size);
  FontAtlasBrush& draw_bg_rt(const Color4f& bg_color,std::string_view rtext);

  Size2f calc_full_size(std::string_view text) const;
  static Size2f calc_full_size(std::string_view text,AssetMan& assets,const FontAtlasStyle& font,
                               const DrawTextParams& p);
  static Size2f calc_full_size(std::string_view text,const FontAtlas& font,const DrawTextParams& p);
  static Size2f calc_full_size(std::string_view text,const Size2f& scaled_rune_size,
                               const Size2f& font_spacing);
  Size2f calc_full_size(const Size2i& grid_size) const;
  static Size2f calc_full_size(const Size2i& grid_size,AssetMan& assets,const FontAtlasStyle& font,
                               const DrawTextParams& p);
  static Size2f calc_full_size(const Size2i& grid_size,const FontAtlas& font,const DrawTextParams& p);
  static Size2f calc_full_size(const Size2i& grid_size,const Size2f& scaled_rune_size,
                               const Size2f& font_spacing);
  Size2f calc_full_size_rt(std::string_view rtext) const;
  static Size2f calc_full_size_rt(std::string_view rtext,AssetMan& assets,const FontAtlasStyle& font,
                                  const DrawTextParams& p);
  static Size2f calc_full_size_rt(std::string_view rtext,const FontAtlas& font,const DrawTextParams& p);
  static Size2f calc_full_size_rt(std::string_view rtext,const Size2f& scaled_rune_size,
                                  const Size2f& font_spacing);

  static Size2i calc_grid_size(std::string_view text);
  static Size2i calc_grid_size_rt(std::string_view rtext);

  Size2f calc_scaled_rune_size() const;
  static Size2f calc_scaled_rune_size(AssetMan& assets,const FontAtlasStyle& font,DrawTextParams p);
  static Size2f calc_scaled_rune_size(const FontAtlas& font,const DrawTextParams& p);
  static Size2f calc_scaled_rune_size(const Size2f& rune_size,const DrawTextParams& p);

  Size2f pick_font_spacing() const;
  static Size2f pick_font_spacing(const FontAtlasStyle& font,const Size2f& custom_font_spacing);
  static Size2f pick_font_spacing(const Size2f& custom_font_spacing);

  FontAtlasBrush& reset_params();
  FontAtlasBrush& set(float font_size,const Color4f& font_color = ColorConsts::kUnset);
  FontAtlasBrush& set(const Pos3f& pos,float font_size = -1.0f,
                      const Color4f& font_color = ColorConsts::kUnset);
  FontAtlasBrush& set(const Pos3f& pos,const Color4f& font_color);
  FontAtlasBrush& set(const Pos3f& pos,const DrawTextParams& p_p);
  FontAtlasBrush& set_font_style(AssetMan& assets,const FontAtlasStyle& font);
  FontAtlasBrush& set_font(AssetMan& assets,AssetIdLike auto font_atlas_id);
  FontAtlasBrush& set_font(FontAtlas& font);
  FontAtlasBrush& set_pos(const Pos3f& p_pos);
  FontAtlasBrush& set_params(const FontAtlasStyle& font);
  FontAtlasBrush& set_params(const PrintParams& pp);

  Renderer& ren() const;
  FontAtlas& font() const;

private:
  std::reference_wrapper<Renderer> ren_ref_;
  std::reference_wrapper<FontAtlas> font_ref_;

  ColorStack color_stack_{};

  FontAtlasBrush& print_imp(std::string_view text,bool is_puts);
  FontAtlasBrush& print_imp(char32_t rune,bool is_puts);
  FontAtlasBrush& print_rt_imp(std::string_view rtext,bool is_puts);
  void print_rt_imp_inline_bgs(std::string_view rtext,const Size2f& rune_size,const Size2f& font_spacing);
  void print_rt_imp_runes(std::string_view rtext,const Size2f& rune_size,const Size2f& font_spacing,
                          bool is_puts);

  void begin_print_rot_and_bg(bool has_rot,bool has_bg_color,const Size2f& full_size);
  void end_print_rot();

  static std::pair<Size2i,bool> calc_grid_size_rt_imp(std::string_view rtext);
};

template <typename... Args>
FontAtlasBrush& FontAtlasBrush::puts(std::format_string<Args...> fmt_text,Args&&... args) {
  return puts(TextUtil::fmt(fmt_text,std::forward<Args>(args)...));
}

template <typename... Args>
FontAtlasBrush& FontAtlasBrush::puts(const PrintParams& pp,std::format_string<Args...> fmt_text,
                                     Args&&... args) {
  return puts(TextUtil::fmt(fmt_text,std::forward<Args>(args)...),pp);
}

template <typename... Args>
FontAtlasBrush& FontAtlasBrush::puts_rt(std::format_string<Args...> fmt_rtext,Args&&... args) {
  return puts_rt(TextUtil::fmt(fmt_rtext,std::forward<Args>(args)...));
}

template <typename... Args>
FontAtlasBrush& FontAtlasBrush::puts_rt(const PrintParams& pp,std::format_string<Args...> fmt_rtext,
                                        Args&&... args) {
  return puts_rt(TextUtil::fmt(fmt_rtext,std::forward<Args>(args)...),pp);
}

template <typename... Args>
FontAtlasBrush& FontAtlasBrush::print(std::format_string<Args...> fmt_text,Args&&... args) {
  return print(TextUtil::fmt(fmt_text,std::forward<Args>(args)...));
}

template <typename... Args>
FontAtlasBrush& FontAtlasBrush::print(const PrintParams& pp,std::format_string<Args...> fmt_text,
                                      Args&&... args) {
  return print(TextUtil::fmt(fmt_text,std::forward<Args>(args)...),pp);
}

template <typename... Args>
FontAtlasBrush& FontAtlasBrush::print_rt(std::format_string<Args...> fmt_rtext,Args&&... args) {
  return print_rt(TextUtil::fmt(fmt_rtext,std::forward<Args>(args)...));
}

template <typename... Args>
FontAtlasBrush& FontAtlasBrush::print_rt(const PrintParams& pp,std::format_string<Args...> fmt_rtext,
                                         Args&&... args) {
  return print_rt(TextUtil::fmt(fmt_rtext,std::forward<Args>(args)...),pp);
}

FontAtlasBrush& FontAtlasBrush::set_font(AssetMan& assets,AssetIdLike auto font_atlas_id) {
  return set_font(assets.font_atlas(font_atlas_id));
}

} // namespace cybel
#endif
