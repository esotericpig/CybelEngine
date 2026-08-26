/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_MATH_SIZE_H_
#define CYBEL_MATH_SIZE_H_

#include "cybel/global.h"

#include "cybel/text/text_util.h"

#include <limits>
#include <ostream>
#include <string_view>
#include <type_traits>

namespace cybel {

template <typename T>
class Pos2;

template <typename T>
class Pos3;

template <typename T>
class Size2 final {
public:
  T w{};
  T h{};

  constexpr auto operator<=>(const Size2& other) const = default;

  constexpr Size2 operator+() const;
  constexpr Size2 operator-() const;
  constexpr Size2& operator++();
  constexpr Size2 operator++(int);
  constexpr Size2& operator--();
  constexpr Size2 operator--(int);

  constexpr Size2& operator+=(const Size2& rhs);
  constexpr Size2& operator-=(const Size2& rhs);
  constexpr Size2& operator*=(const Size2& rhs);
  constexpr Size2& operator/=(const Size2& rhs);

  constexpr bool in_bounds(const Pos2<T>& pos,const Size2& size) const;
  constexpr bool in_bounds(const Pos3<T>& pos,const Size2& size) const;

  constexpr Size2& set(T w,T h);

  constexpr T area() const;
  constexpr float aspect_ratio() const;

  template <typename T2>
  constexpr Size2<T2> to_size2() const;
};

template <typename T>
constexpr Size2<T> operator+(const Size2<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Size2<T> operator+(const Size2<T>& lhs,T scalar);
template <typename T>
constexpr Size2<T> operator-(const Size2<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Size2<T> operator-(const Size2<T>& lhs,T scalar);
template <typename T>
constexpr Size2<T> operator*(const Size2<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Size2<T> operator*(const Size2<T>& lhs,T scalar);
template <typename T>
constexpr Size2<T> operator/(const Size2<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Size2<T> operator/(const Size2<T>& lhs,T scalar);

template <typename T>
std::ostream& operator<<(std::ostream& out,const Size2<T>& size);

static_assert(std::is_aggregate_v<Size2<int>>);

using Size2f = Size2<float>;
using Size2i = Size2<int>;

template <typename T>
constexpr Size2<T> Size2<T>::operator+() const {
  return *this;
}

template <typename T>
constexpr Size2<T> Size2<T>::operator-() const {
  return Size2{-w,-h};
}

template <typename T>
constexpr Size2<T>& Size2<T>::operator++() {
  ++w;
  ++h;

  return *this;
}

template <typename T>
constexpr Size2<T> Size2<T>::operator++(int) {
  return Size2{w++,h++};
}

template <typename T>
constexpr Size2<T>& Size2<T>::operator--() {
  --w;
  --h;

  return *this;
}

template <typename T>
constexpr Size2<T> Size2<T>::operator--(int) {
  return Size2{w--,h--};
}

template <typename T>
constexpr Size2<T>& Size2<T>::operator+=(const Size2& rhs) {
  w += rhs.w;
  h += rhs.h;

  return *this;
}

template <typename T>
constexpr Size2<T>& Size2<T>::operator-=(const Size2& rhs) {
  w -= rhs.w;
  h -= rhs.h;

  return *this;
}

template <typename T>
constexpr Size2<T>& Size2<T>::operator*=(const Size2& rhs) {
  w *= rhs.w;
  h *= rhs.h;

  return *this;
}

template <typename T>
constexpr Size2<T>& Size2<T>::operator/=(const Size2& rhs) {
  w /= rhs.w;
  h /= rhs.h;

  return *this;
}

template <typename T>
constexpr Size2<T> operator+(const Size2<T>& lhs,const Size2<T>& rhs) {
  return Size2{lhs.w + rhs.w,lhs.h + rhs.h};
}

template <typename T>
constexpr Size2<T> operator+(const Size2<T>& lhs,T scalar) {
  return Size2{lhs.w + scalar,lhs.h + scalar};
}

template <typename T>
constexpr Size2<T> operator-(const Size2<T>& lhs,const Size2<T>& rhs) {
  return Size2{lhs.w - rhs.w,lhs.h - rhs.h};
}

template <typename T>
constexpr Size2<T> operator-(const Size2<T>& lhs,T scalar) {
  return Size2{lhs.w - scalar,lhs.h - scalar};
}

template <typename T>
constexpr Size2<T> operator*(const Size2<T>& lhs,const Size2<T>& rhs) {
  return Size2{lhs.w * rhs.w,lhs.h * rhs.h};
}

template <typename T>
constexpr Size2<T> operator*(const Size2<T>& lhs,T scalar) {
  return Size2{lhs.w * scalar,lhs.h * scalar};
}

template <typename T>
constexpr Size2<T> operator/(const Size2<T>& lhs,const Size2<T>& rhs) {
  return Size2{lhs.w / rhs.w,lhs.h / rhs.h};
}

template <typename T>
constexpr Size2<T> operator/(const Size2<T>& lhs,T scalar) {
  return Size2{lhs.w / scalar,lhs.h / scalar};
}

template <typename T>
std::ostream& operator<<(std::ostream& out,const Size2<T>& size) {
  return out << size.w << 'x' << size.h;
}

template <typename T>
constexpr bool Size2<T>::in_bounds(const Pos2<T>& pos,const Size2& size) const {
  return ((pos.x + size.w) >= 0 && pos.x < w) &&
         ((pos.y + size.h) >= 0 && pos.y < h);
}

template <typename T>
constexpr bool Size2<T>::in_bounds(const Pos3<T>& pos,const Size2& size) const {
  return ((pos.x + size.w) >= 0 && pos.x < w) &&
         ((pos.y + size.h) >= 0 && pos.y < h);
}

template <typename T>
constexpr Size2<T>& Size2<T>::set(T w,T h) {
  this->w = w;
  this->h = h;

  return *this;
}

template <typename T>
constexpr T Size2<T>::area() const { return w * h; }

template <typename T>
constexpr float Size2<T>::aspect_ratio() const {
  if(h == 0) [[unlikely]] { return 0.0f; }

  return static_cast<float>(w) / static_cast<float>(h);
}

template <typename T>
template <typename T2>
constexpr Size2<T2> Size2<T>::to_size2() const {
  return Size2<T2>{static_cast<T2>(w),static_cast<T2>(h)};
}

namespace SizeConsts {
  template <typename T>
  constexpr Size2<T> unset2() {
    return Size2<T>{
      .w = std::numeric_limits<T>::lowest(),
      .h = std::numeric_limits<T>::lowest(),
    };
  }

  template <typename T>
  constexpr Size2<T> unscaled2() {
    return Size2<T>{.w = T{1},.h = T{1}};
  }

  inline constexpr Size2f kUnset2f = unset2<float>();
  inline constexpr Size2i kUnset2i = unset2<int>();
  inline constexpr Size2f kUnscaled2f = unscaled2<float>();
  inline constexpr Size2i kUnscaled2i = unscaled2<int>();
}

} // namespace cybel

template <typename T>
struct std::formatter<cybel::Size2<T>> : std::formatter<std::string_view> {
  auto format(const cybel::Size2<T>& size,auto& ctx) const {
    auto out = std::format("{}x{}",size.w,size.h);

    return std::formatter<std::string_view>::format(out,ctx);
  }
};

#endif
