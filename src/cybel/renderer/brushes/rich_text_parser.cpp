/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "rich_text_parser.h"

#include "cybel/renderer/renderer.h"

namespace cybel {

RichTextParser::RichTextParser(std::string_view rtext)
  : it_{RuneIterator::begin(rtext)},
    it_end_{RuneIterator::end(rtext)} {}

bool RichTextParser::next_token() {
  if(it_ == it_end_) { return false; }

  rune_ = it_->rune;
  ++it_;
  token_ = RichTextToken::kRune;

  if(is_escaped_) {
    is_escaped_ = false;
    return true;
  }
  if(it_ == it_end_) {
    return true;
  }

  switch(rune_) {
    case kStyleBeginChar: {
      // Double Dragon.
      if(it_->rune == kStyleBeginChar) {
        ++it_;
        has_style_part_ = (it_ != it_end_);

        parse_style();

        token_ = RichTextToken::kStyleBegin;
      }
    } break;

    case kStyleEndChar: {
      // Double Dragon.
      if(it_->rune == kStyleEndChar) {
        ++it_;
        token_ = RichTextToken::kStyleEnd;
      }
    } break;

    case kEscapeChar: {
      // Escape is escaped.
      if(it_->rune == kEscapeChar) {
        ++it_;
      }
      // Style tag is escaped.
      else if(const auto peek_i = it_->index + 1; peek_i < it_.str().size()) {
        const auto peek_c = it_.str()[peek_i];

        if((it_->rune == kStyleBeginChar && peek_c == kStyleBeginChar) ||
           (it_->rune == kStyleEndChar && peek_c == kStyleEndChar)) {
          rune_ = it_->rune;
          ++it_;
          is_escaped_ = true;
        }
      }
    } break;
  }

  return true;
}

void RichTextParser::parse_style() {
  color_text_ = parse_style_part();
  bg_color_text_ = parse_style_part();

  has_style_part_ = false;
}

std::string_view RichTextParser::parse_style_part() {
  if(!has_style_part_) { return std::string_view{}; }
  has_style_part_ = false;

  const auto i_begin = it_->index;
  auto i_end = i_begin;

  do {
    if(it_->rune == kStylePartSepChar || it_->rune == kStyleTextSepChar) {
      has_style_part_ = (it_->rune == kStylePartSepChar);
      i_end = it_->index;
      ++it_;

      break;
    }
  } while((++it_) != it_end_);

  return it_.str().substr(i_begin,i_end - i_begin);
}

Color4f RichTextParser::parse_color(const Renderer& ren,const Color4f& fallback) const {
  return parse_color_text(color_text_,ren,fallback);
}

Color4f RichTextParser::parse_bg_color(const Renderer& ren,const Color4f& fallback) const {
  return parse_color_text(bg_color_text_,ren,fallback);
}

Color4f RichTextParser::parse_color_text(std::string_view color_text,const Renderer& ren,
                                         const Color4f& fallback) const {
  if(color_text.empty()) { return fallback; }

  // RGB `#112233` or RGBA `#11223344`.
  if(color_text.length() >= 7 && color_text[0] == '#') {
    return Color4f::hex(color_text,fallback);
  }
  if(const auto* color_ptr = ren.font_color(color_text)) {
    return *color_ptr;
  }

  return fallback;
}

RichTextToken RichTextParser::token() const { return token_; }

char32_t RichTextParser::rune() const { return rune_; }

bool RichTextParser::has_color() const { return !color_text_.empty(); }

bool RichTextParser::has_bg_color() const { return !bg_color_text_.empty(); }

} // namespace cybel
