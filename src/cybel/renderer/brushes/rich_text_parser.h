/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_BRUSHES_RICH_TEXT_PARSER_H_
#define CYBEL_RENDERER_BRUSHES_RICH_TEXT_PARSER_H_

#include "cybel/global.h"

#include "cybel/gfx/color.h"
#include "cybel/text/rune_iterator.h"

#include <string_view>

namespace cybel {

class Renderer;

enum class RichTextToken {
  kRune,
  kStyleBegin,
  kStyleEnd,
};

class RichTextParser final {
public:
  explicit RichTextParser(std::string_view rtext);

  bool next_token();

  Color4f parse_color(const Renderer& ren,const Color4f& fallback) const;
  Color4f parse_bg_color(const Renderer& ren,const Color4f& fallback) const;

  RichTextToken token() const;
  char32_t rune() const;
  bool has_color() const;
  bool has_bg_color() const;

private:
  // ASCII chars instead of runes so can do fast peeks by index,
  // which is allowed in UTF-8 with ASCII chars.
  static constexpr auto kStyleBeginChar = '[';
  static constexpr auto kStyleEndChar = ']';
  static constexpr auto kStylePartSepChar = '/';
  static constexpr auto kStyleTextSepChar = ' ';
  static constexpr auto kEscapeChar = '^';

  RuneIterator it_{};
  RuneIterator it_end_{};

  RichTextToken token_{};
  bool is_escaped_ = false;
  bool has_style_part_ = false;

  char32_t rune_{};
  std::string_view color_text_{};
  std::string_view bg_color_text_{};

  void parse_style();
  std::string_view parse_style_part();
  Color4f parse_color_text(std::string_view color_text,const Renderer& ren,const Color4f& fallback) const;
};

} // namespace cybel
#endif
