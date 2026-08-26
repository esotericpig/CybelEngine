/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_MATH_POS_H_
#define CYBEL_MATH_POS_H_

#include "cybel/global.h"

#include "cybel/text/text_util.h"

#include <limits>
#include <ostream>
#include <string_view>
#include <type_traits>

namespace cybel {

template <typename T>
class Size2;

template <typename T>
class Pos3;

template <typename T>
class Pos2 final {
public:
  T x{};
  T y{};

  constexpr auto operator<=>(const Pos2& other) const = default;

  constexpr Pos2 operator+() const;
  constexpr Pos2 operator-() const;
  constexpr Pos2& operator++();
  constexpr Pos2 operator++(int);
  constexpr Pos2& operator--();
  constexpr Pos2 operator--(int);

  constexpr Pos2& operator+=(const Pos2& rhs);
  constexpr Pos2& operator+=(const Size2<T>& rhs);
  constexpr Pos2& operator-=(const Pos2& rhs);
  constexpr Pos2& operator-=(const Size2<T>& rhs);
  constexpr Pos2& operator*=(const Pos2& rhs);
  constexpr Pos2& operator*=(const Size2<T>& rhs);
  constexpr Pos2& operator/=(const Pos2& rhs);
  constexpr Pos2& operator/=(const Size2<T>& rhs);

  constexpr Pos2& set(T x,T y);

  template <typename T2>
  constexpr Pos2<T2> to_pos2() const;
  template <typename T2>
  constexpr Pos3<T2> to_pos3() const;
};

template <typename T>
constexpr Pos2<T> operator+(const Pos2<T>& lhs,const Pos2<T>& rhs);
template <typename T>
constexpr Pos2<T> operator+(const Pos2<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Pos2<T> operator+(const Pos2<T>& lhs,T scalar);
template <typename T>
constexpr Pos2<T> operator-(const Pos2<T>& lhs,const Pos2<T>& rhs);
template <typename T>
constexpr Pos2<T> operator-(const Pos2<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Pos2<T> operator-(const Pos2<T>& lhs,T scalar);
template <typename T>
constexpr Pos2<T> operator*(const Pos2<T>& lhs,const Pos2<T>& rhs);
template <typename T>
constexpr Pos2<T> operator*(const Pos2<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Pos2<T> operator*(const Pos2<T>& lhs,T scalar);
template <typename T>
constexpr Pos2<T> operator/(const Pos2<T>& lhs,const Pos2<T>& rhs);
template <typename T>
constexpr Pos2<T> operator/(const Pos2<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Pos2<T> operator/(const Pos2<T>& lhs,T scalar);

template <typename T>
std::ostream& operator<<(std::ostream& out,const Pos2<T>& pos);

static_assert(std::is_aggregate_v<Pos2<int>>);

using Pos2f = Pos2<float>;
using Pos2i = Pos2<int>;

template <typename T>
class Pos3 final {
public:
  T x{};
  T y{};
  T z{};

  constexpr auto operator<=>(const Pos3& other) const = default;

  constexpr Pos3 operator+() const;
  constexpr Pos3 operator-() const;
  constexpr Pos3& operator++();
  constexpr Pos3 operator++(int);
  constexpr Pos3& operator--();
  constexpr Pos3 operator--(int);

  constexpr Pos3& operator+=(const Pos3& rhs);
  constexpr Pos3& operator+=(const Size2<T>& rhs);
  constexpr Pos3& operator-=(const Pos3& rhs);
  constexpr Pos3& operator-=(const Size2<T>& rhs);
  constexpr Pos3& operator*=(const Pos3& rhs);
  constexpr Pos3& operator*=(const Size2<T>& rhs);
  constexpr Pos3& operator/=(const Pos3& rhs);
  constexpr Pos3& operator/=(const Size2<T>& rhs);

  constexpr Pos3& set(T x,T y);
  constexpr Pos3& set(T x,T y,T z);

  template <typename T2>
  constexpr Pos2<T2> to_pos2() const;
  template <typename T2>
  constexpr Pos3<T2> to_pos3() const;
};

template <typename T>
constexpr Pos3<T> operator+(const Pos3<T>& lhs,const Pos3<T>& rhs);
template <typename T>
constexpr Pos3<T> operator+(const Pos3<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Pos3<T> operator+(const Pos3<T>& lhs,T scalar);
template <typename T>
constexpr Pos3<T> operator-(const Pos3<T>& lhs,const Pos3<T>& rhs);
template <typename T>
constexpr Pos3<T> operator-(const Pos3<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Pos3<T> operator-(const Pos3<T>& lhs,T scalar);
template <typename T>
constexpr Pos3<T> operator*(const Pos3<T>& lhs,const Pos3<T>& rhs);
template <typename T>
constexpr Pos3<T> operator*(const Pos3<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Pos3<T> operator*(const Pos3<T>& lhs,T scalar);
template <typename T>
constexpr Pos3<T> operator/(const Pos3<T>& lhs,const Pos3<T>& rhs);
template <typename T>
constexpr Pos3<T> operator/(const Pos3<T>& lhs,const Size2<T>& rhs);
template <typename T>
constexpr Pos3<T> operator/(const Pos3<T>& lhs,T scalar);

template <typename T>
std::ostream& operator<<(std::ostream& out,const Pos3<T>& pos);

static_assert(std::is_aggregate_v<Pos3<int>>);

using Pos3f = Pos3<float>;
using Pos3i = Pos3<int>;

struct Pos4f final {
  float x1{};
  float y1{};
  float x2{};
  float y2{};
};

struct Pos5f final {
  float x1{};
  float y1{};
  float x2{};
  float y2{};
  float z{};
};

template <typename T>
constexpr Pos2<T> Pos2<T>::operator+() const {
  return *this;
}

template <typename T>
constexpr Pos2<T> Pos2<T>::operator-() const {
  return Pos2{-x,-y};
}

template <typename T>
constexpr Pos2<T>& Pos2<T>::operator++() {
  ++x;
  ++y;

  return *this;
}

template <typename T>
constexpr Pos2<T> Pos2<T>::operator++(int) {
  return Pos2{x++,y++};
}

template <typename T>
constexpr Pos2<T>& Pos2<T>::operator--() {
  --x;
  --y;

  return *this;
}

template <typename T>
constexpr Pos2<T> Pos2<T>::operator--(int) {
  return Pos2{x--,y--};
}

template <typename T>
constexpr Pos2<T>& Pos2<T>::operator+=(const Pos2& rhs) {
  x += rhs.x;
  y += rhs.y;

  return *this;
}

template <typename T>
constexpr Pos2<T>& Pos2<T>::operator+=(const Size2<T>& rhs) {
  x += rhs.w;
  y += rhs.h;

  return *this;
}

template <typename T>
constexpr Pos2<T>& Pos2<T>::operator-=(const Pos2& rhs) {
  x -= rhs.x;
  y -= rhs.y;

  return *this;
}

template <typename T>
constexpr Pos2<T>& Pos2<T>::operator-=(const Size2<T>& rhs) {
  x -= rhs.w;
  y -= rhs.h;

  return *this;
}

template <typename T>
constexpr Pos2<T>& Pos2<T>::operator*=(const Pos2& rhs) {
  x *= rhs.x;
  y *= rhs.y;

  return *this;
}

template <typename T>
constexpr Pos2<T>& Pos2<T>::operator*=(const Size2<T>& rhs) {
  x *= rhs.w;
  y *= rhs.h;

  return *this;
}

template <typename T>
constexpr Pos2<T>& Pos2<T>::operator/=(const Pos2& rhs) {
  x /= rhs.x;
  y /= rhs.y;

  return *this;
}

template <typename T>
constexpr Pos2<T>& Pos2<T>::operator/=(const Size2<T>& rhs) {
  x /= rhs.w;
  y /= rhs.h;

  return *this;
}

template <typename T>
constexpr Pos2<T> operator+(const Pos2<T>& lhs,const Pos2<T>& rhs) {
  return Pos2{lhs.x + rhs.x,lhs.y + rhs.y};
}

template <typename T>
constexpr Pos2<T> operator+(const Pos2<T>& lhs,const Size2<T>& rhs) {
  return Pos2{lhs.x + rhs.w,lhs.y + rhs.h};
}

template <typename T>
constexpr Pos2<T> operator+(const Pos2<T>& lhs,T scalar) {
  return Pos2{lhs.x + scalar,lhs.y + scalar};
}

template <typename T>
constexpr Pos2<T> operator-(const Pos2<T>& lhs,const Pos2<T>& rhs) {
  return Pos2{lhs.x - rhs.x,lhs.y - rhs.y};
}

template <typename T>
constexpr Pos2<T> operator-(const Pos2<T>& lhs,const Size2<T>& rhs) {
  return Pos2{lhs.x - rhs.w,lhs.y - rhs.h};
}

template <typename T>
constexpr Pos2<T> operator-(const Pos2<T>& lhs,T scalar) {
  return Pos2{lhs.x - scalar,lhs.y - scalar};
}

template <typename T>
constexpr Pos2<T> operator*(const Pos2<T>& lhs,const Pos2<T>& rhs) {
  return Pos2{lhs.x * rhs.x,lhs.y * rhs.y};
}

template <typename T>
constexpr Pos2<T> operator*(const Pos2<T>& lhs,const Size2<T>& rhs) {
  return Pos2{lhs.x * rhs.w,lhs.y * rhs.h};
}

template <typename T>
constexpr Pos2<T> operator*(const Pos2<T>& lhs,T scalar) {
  return Pos2{lhs.x * scalar,lhs.y * scalar};
}

template <typename T>
constexpr Pos2<T> operator/(const Pos2<T>& lhs,const Pos2<T>& rhs) {
  return Pos2{lhs.x / rhs.x,lhs.y / rhs.y};
}

template <typename T>
constexpr Pos2<T> operator/(const Pos2<T>& lhs,const Size2<T>& rhs) {
  return Pos2{lhs.x / rhs.w,lhs.y / rhs.h};
}

template <typename T>
constexpr Pos2<T> operator/(const Pos2<T>& lhs,T scalar) {
  return Pos2{lhs.x / scalar,lhs.y / scalar};
}

template <typename T>
std::ostream& operator<<(std::ostream& out,const Pos2<T>& pos) {
  return out << '(' << pos.x << ',' << pos.y << ')';
}

template <typename T>
constexpr Pos2<T>& Pos2<T>::set(T x,T y) {
  this->x = x;
  this->y = y;

  return *this;
}

template <typename T>
template <typename T2>
constexpr Pos2<T2> Pos2<T>::to_pos2() const {
  return Pos2<T2>{static_cast<T2>(x),static_cast<T2>(y)};
}

template <typename T>
template <typename T2>
constexpr Pos3<T2> Pos2<T>::to_pos3() const {
  return Pos3<T2>{static_cast<T2>(x),static_cast<T2>(y)};
}

template <typename T>
constexpr Pos3<T> Pos3<T>::operator+() const {
  return *this;
}

template <typename T>
constexpr Pos3<T> Pos3<T>::operator-() const {
  return Pos3{-x,-y,-z};
}

template <typename T>
constexpr Pos3<T>& Pos3<T>::operator++() {
  ++x;
  ++y;
  ++z;

  return *this;
}

template <typename T>
constexpr Pos3<T> Pos3<T>::operator++(int) {
  return Pos3{x++,y++,z++};
}

template <typename T>
constexpr Pos3<T>& Pos3<T>::operator--() {
  --x;
  --y;
  --z;

  return *this;
}

template <typename T>
constexpr Pos3<T> Pos3<T>::operator--(int) {
  return Pos3{x--,y--,z--};
}

template <typename T>
constexpr Pos3<T>& Pos3<T>::operator+=(const Pos3& rhs) {
  x += rhs.x;
  y += rhs.y;
  z += rhs.z;

  return *this;
}

template <typename T>
constexpr Pos3<T>& Pos3<T>::operator+=(const Size2<T>& rhs) {
  x += rhs.w;
  y += rhs.h;

  return *this;
}

template <typename T>
constexpr Pos3<T>& Pos3<T>::operator-=(const Pos3& rhs) {
  x -= rhs.x;
  y -= rhs.y;
  z -= rhs.z;

  return *this;
}

template <typename T>
constexpr Pos3<T>& Pos3<T>::operator-=(const Size2<T>& rhs) {
  x -= rhs.w;
  y -= rhs.h;

  return *this;
}

template <typename T>
constexpr Pos3<T>& Pos3<T>::operator*=(const Pos3& rhs) {
  x *= rhs.x;
  y *= rhs.y;
  z *= rhs.z;

  return *this;
}

template <typename T>
constexpr Pos3<T>& Pos3<T>::operator*=(const Size2<T>& rhs) {
  x *= rhs.w;
  y *= rhs.h;

  return *this;
}

template <typename T>
constexpr Pos3<T>& Pos3<T>::operator/=(const Pos3& rhs) {
  x /= rhs.x;
  y /= rhs.y;
  z /= rhs.z;

  return *this;
}

template <typename T>
constexpr Pos3<T>& Pos3<T>::operator/=(const Size2<T>& rhs) {
  x /= rhs.w;
  y /= rhs.h;

  return *this;
}

template <typename T>
constexpr Pos3<T> operator+(const Pos3<T>& lhs,const Pos3<T>& rhs) {
  return Pos3{lhs.x + rhs.x,lhs.y + rhs.y,lhs.z + rhs.z};
}

template <typename T>
constexpr Pos3<T> operator+(const Pos3<T>& lhs,const Size2<T>& rhs) {
  return Pos3{lhs.x + rhs.w,lhs.y + rhs.h,lhs.z};
}

template <typename T>
constexpr Pos3<T> operator+(const Pos3<T>& lhs,T scalar) {
  return Pos3{lhs.x + scalar,lhs.y + scalar,lhs.z + scalar};
}

template <typename T>
constexpr Pos3<T> operator-(const Pos3<T>& lhs,const Pos3<T>& rhs) {
  return Pos3{lhs.x - rhs.x,lhs.y - rhs.y,lhs.z - rhs.z};
}

template <typename T>
constexpr Pos3<T> operator-(const Pos3<T>& lhs,const Size2<T>& rhs) {
  return Pos3{lhs.x - rhs.w,lhs.y - rhs.h,lhs.z};
}

template <typename T>
constexpr Pos3<T> operator-(const Pos3<T>& lhs,T scalar) {
  return Pos3{lhs.x - scalar,lhs.y - scalar,lhs.z - scalar};
}

template <typename T>
constexpr Pos3<T> operator*(const Pos3<T>& lhs,const Pos3<T>& rhs) {
  return Pos3{lhs.x * rhs.x,lhs.y * rhs.y,lhs.z * rhs.z};
}

template <typename T>
constexpr Pos3<T> operator*(const Pos3<T>& lhs,const Size2<T>& rhs) {
  return Pos3{lhs.x * rhs.w,lhs.y * rhs.h,lhs.z};
}

template <typename T>
constexpr Pos3<T> operator*(const Pos3<T>& lhs,T scalar) {
  return Pos3{lhs.x * scalar,lhs.y * scalar,lhs.z * scalar};
}

template <typename T>
constexpr Pos3<T> operator/(const Pos3<T>& lhs,const Pos3<T>& rhs) {
  return Pos3{lhs.x / rhs.x,lhs.y / rhs.y,lhs.z / rhs.z};
}

template <typename T>
constexpr Pos3<T> operator/(const Pos3<T>& lhs,const Size2<T>& rhs) {
  return Pos3{lhs.x / rhs.w,lhs.y / rhs.h,lhs.z};
}

template <typename T>
constexpr Pos3<T> operator/(const Pos3<T>& lhs,T scalar) {
  return Pos3{lhs.x / scalar,lhs.y / scalar,lhs.z / scalar};
}

template <typename T>
std::ostream& operator<<(std::ostream& out,const Pos3<T>& pos) {
  return out << '(' << pos.x << ',' << pos.y << ',' << pos.z << ')';
}

template <typename T>
constexpr Pos3<T>& Pos3<T>::set(T x,T y) { return set(x,y,z); }

template <typename T>
constexpr Pos3<T>& Pos3<T>::set(T x,T y,T z) {
  this->x = x;
  this->y = y;
  this->z = z;

  return *this;
}

template <typename T>
template <typename T2>
constexpr Pos2<T2> Pos3<T>::to_pos2() const {
  return Pos2<T2>{static_cast<T2>(x),static_cast<T2>(y)};
}

template <typename T>
template <typename T2>
constexpr Pos3<T2> Pos3<T>::to_pos3() const {
  return Pos3<T2>{static_cast<T2>(x),static_cast<T2>(y),static_cast<T2>(z)};
}

namespace PosConsts {
  template <typename T>
  constexpr Pos2<T> unset2() {
    return Pos2<T>{
      .x = std::numeric_limits<T>::lowest(),
      .y = std::numeric_limits<T>::lowest(),
    };
  }

  template <typename T>
  constexpr Pos3<T> unset3() {
    return Pos3<T>{
      .x = std::numeric_limits<T>::lowest(),
      .y = std::numeric_limits<T>::lowest(),
      .z = std::numeric_limits<T>::lowest(),
    };
  }

  inline constexpr Pos2f kUnset2f = unset2<float>();
  inline constexpr Pos2i kUnset2i = unset2<int>();

  inline constexpr Pos3f kUnset3f = unset3<float>();
  inline constexpr Pos3i kUnset3i = unset3<int>();
}

} // namespace cybel

template <typename T>
struct std::formatter<cybel::Pos2<T>> : std::formatter<std::string_view> {
  auto format(const cybel::Pos2<T>& pos,auto& ctx) const {
    auto out = std::format("({},{})",pos.x,pos.y);

    return std::formatter<std::string_view>::format(out,ctx);
  }
};

template <typename T>
struct std::formatter<cybel::Pos3<T>> : std::formatter<std::string_view> {
  auto format(const cybel::Pos3<T>& pos,auto& ctx) const {
    auto out = std::format("({},{},{})",pos.x,pos.y,pos.z);

    return std::formatter<std::string_view>::format(out,ctx);
  }
};

#endif
