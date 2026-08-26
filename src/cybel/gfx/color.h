/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_GFX_COLOR_H_
#define CYBEL_GFX_COLOR_H_

#include "cybel/global.h"

#include <cstdint>
#include <limits>
#include <string>
#include <string_view>

namespace cybel {

/// Color of floats in range [0.0,1.0].
class Color4f final {
public:
  float r = 0.0f;
  float g = 0.0f;
  float b = 0.0f;
  float a = 1.0f;

  static constexpr Color4f hex(std::uint32_t rgb,std::uint8_t a = 255) noexcept;
  static Color4f hex(std::string_view str,const Color4f& fallback) noexcept;
  static constexpr Color4f bytes(std::uint8_t rgb,std::uint8_t a = 255) noexcept;
  static constexpr Color4f bytes(std::uint8_t r,std::uint8_t g,std::uint8_t b,std::uint8_t a = 255) noexcept;

  constexpr Color4f() noexcept = default;
  explicit constexpr Color4f(float rgb,float a = 1.0f) noexcept;
  explicit constexpr Color4f(float r,float g,float b,float a = 1.0f) noexcept;

  constexpr auto operator<=>(const Color4f& other) const = default;

  constexpr Color4f& set(float rgb);
  constexpr Color4f& set(float rgb,float a);
  constexpr Color4f& set(float r,float g,float b);
  constexpr Color4f& set(float r,float g,float b,float a);
  constexpr Color4f& set_hex(std::uint32_t rgb);
  constexpr Color4f& set_hex(std::uint32_t rgb,std::uint8_t a);
  constexpr Color4f& set_bytes(std::uint8_t rgb);
  constexpr Color4f& set_bytes(std::uint8_t rgb,std::uint8_t a);
  constexpr Color4f& set_bytes(std::uint8_t r,std::uint8_t g,std::uint8_t b);
  constexpr Color4f& set_bytes(std::uint8_t r,std::uint8_t g,std::uint8_t b,std::uint8_t a);

  constexpr Color4f with_r(float r) const;
  constexpr Color4f with_g(float g) const;
  constexpr Color4f with_b(float b) const;
  constexpr Color4f with_a(float a) const;
  constexpr Color4f with_byte_r(std::uint8_t r) const;
  constexpr Color4f with_byte_g(std::uint8_t g) const;
  constexpr Color4f with_byte_b(std::uint8_t b) const;
  constexpr Color4f with_byte_a(std::uint8_t a) const;

  std::uint8_t byte_r() const;
  std::uint8_t byte_g() const;
  std::uint8_t byte_b() const;
  std::uint8_t byte_a() const;

  std::string to_str() const;
  std::string to_hex_str() const;
  std::string to_byte_str() const;
};

constexpr Color4f Color4f::hex(std::uint32_t rgb,std::uint8_t a) noexcept {
  return Color4f{}.set_hex(rgb,a);
}

constexpr Color4f Color4f::bytes(std::uint8_t rgb,std::uint8_t a) noexcept {
  return Color4f{}.set_bytes(rgb,a);
}

constexpr Color4f Color4f::bytes(std::uint8_t r,std::uint8_t g,std::uint8_t b,std::uint8_t a) noexcept {
  return Color4f{}.set_bytes(r,g,b,a);
}

constexpr Color4f::Color4f(float rgb,float a) noexcept {
  set(rgb,a);
}

constexpr Color4f::Color4f(float r,float g,float b,float a) noexcept {
  set(r,g,b,a);
}

constexpr Color4f& Color4f::set(float rgb) { return set(rgb,a); }

constexpr Color4f& Color4f::set(float rgb,float a) { return set(rgb,rgb,rgb,a); }

constexpr Color4f& Color4f::set(float r,float g,float b) { return set(r,g,b,a); }

constexpr Color4f& Color4f::set(float r,float g,float b,float a) {
  this->r = r;
  this->g = g;
  this->b = b;
  this->a = a;

  return *this;
}

constexpr Color4f& Color4f::set_hex(std::uint32_t rgb) {
  return set_bytes(
    static_cast<std::uint8_t>((rgb >> 16) & 0xff),
    static_cast<std::uint8_t>((rgb >>  8) & 0xff),
    static_cast<std::uint8_t>((rgb      ) & 0xff)
  );
}

constexpr Color4f& Color4f::set_hex(std::uint32_t rgb,std::uint8_t a) {
  return set_bytes(
    static_cast<std::uint8_t>((rgb >> 16) & 0xff),
    static_cast<std::uint8_t>((rgb >>  8) & 0xff),
    static_cast<std::uint8_t>((rgb      ) & 0xff),
    a
  );
}

constexpr Color4f& Color4f::set_bytes(std::uint8_t rgb) { return set_bytes(rgb,rgb,rgb); }

constexpr Color4f& Color4f::set_bytes(std::uint8_t rgb,std::uint8_t a) { return set_bytes(rgb,rgb,rgb,a); }

constexpr Color4f& Color4f::set_bytes(std::uint8_t r,std::uint8_t g,std::uint8_t b) {
  return set(
    static_cast<float>(r) / 255.0f,
    static_cast<float>(g) / 255.0f,
    static_cast<float>(b) / 255.0f
  );
}

constexpr Color4f& Color4f::set_bytes(std::uint8_t r,std::uint8_t g,std::uint8_t b,std::uint8_t a) {
  return set(
    static_cast<float>(r) / 255.0f,
    static_cast<float>(g) / 255.0f,
    static_cast<float>(b) / 255.0f,
    static_cast<float>(a) / 255.0f
  );
}

constexpr Color4f Color4f::with_r(float r) const { return Color4f{r,g,b,a}; }

constexpr Color4f Color4f::with_g(float g) const { return Color4f{r,g,b,a}; }

constexpr Color4f Color4f::with_b(float b) const { return Color4f{r,g,b,a}; }

constexpr Color4f Color4f::with_a(float a) const { return Color4f{r,g,b,a}; }

constexpr Color4f Color4f::with_byte_r(std::uint8_t r) const {
  return Color4f{static_cast<float>(r) / 255.0f,g,b,a};
}

constexpr Color4f Color4f::with_byte_g(std::uint8_t g) const {
  return Color4f{r,static_cast<float>(g) / 255.0f,b,a};
}

constexpr Color4f Color4f::with_byte_b(std::uint8_t b) const {
  return Color4f{r,g,static_cast<float>(b) / 255.0f,a};
}

constexpr Color4f Color4f::with_byte_a(std::uint8_t a) const {
  return Color4f{r,g,b,static_cast<float>(a) / 255.0f};
}

namespace ColorConsts {
  // NOTE: If add another color, also update Renderer.font_colors_.

  // 0 alpha is useful for quickly deciding whether to draw a primitive (quad) or not.
  inline constexpr Color4f kUnset{std::numeric_limits<float>::lowest(),0.0f};
  inline constexpr auto kBlack = Color4f::hex(0x000000);
  inline constexpr auto kBlue = Color4f::hex(0x0000ff);
  inline constexpr auto kBrown = Color4f::hex(0x964b00);
  inline constexpr auto kCopper = Color4f::hex(0xb87333);
  inline constexpr auto kCyan = Color4f::hex(0x00ffff);
  inline constexpr auto kGreen = Color4f::hex(0x00ff00);
  inline constexpr auto kHotPink = Color4f::hex(0xff69b4);
  inline constexpr auto kMagenta = Color4f::hex(0xff00ff);
  inline constexpr auto kPink = Color4f::hex(0xffc0cb);
  inline constexpr auto kPurple = Color4f::hex(0xff00ff);
  inline constexpr auto kRed = Color4f::hex(0xff0000);
  inline constexpr auto kWhite = Color4f::hex(0xffffff);
  inline constexpr auto kYellow = Color4f::hex(0xffff00);
}

} // namespace cybel
#endif
