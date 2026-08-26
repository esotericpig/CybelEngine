/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_MATH_RECT_H_
#define CYBEL_MATH_RECT_H_

#include "cybel/global.h"

#include "cybel/math/pos.h"
#include "cybel/math/size.h"
#include "cybel/text/text_util.h"

#include <ostream>
#include <string_view>
#include <type_traits>

namespace cybel {

template <typename T>
class Rect4 final {
public:
  Pos2<T> pos{};
  Size2<T> size{};

  constexpr auto operator<=>(const Rect4& other) const = default;

  constexpr Rect4& set(T x,T y,T w,T h);
  constexpr Rect4& set(const Pos2<T>& pos,const Size2<T>& size);

  constexpr T& x();
  constexpr T x() const;
  constexpr T& y();
  constexpr T y() const;
  constexpr T& w();
  constexpr T w() const;
  constexpr T& h();
  constexpr T h() const;
};

template <typename T>
std::ostream& operator<<(std::ostream& out,const Rect4<T>& rect);

static_assert(std::is_aggregate_v<Rect4<int>>);

using Rect4f = Rect4<float>;
using Rect4i = Rect4<int>;

template <typename T>
class Rect5 final {
public:
  Pos3<T> pos{};
  Size2<T> size{};

  constexpr auto operator<=>(const Rect5& other) const = default;

  constexpr Rect5& set(T x,T y,T w,T h);
  constexpr Rect5& set(T x,T y,T z,T w,T h);
  constexpr Rect5& set(const Pos3<T>& pos,const Size2<T>& size);

  constexpr T& x();
  constexpr T x() const;
  constexpr T& y();
  constexpr T y() const;
  constexpr T& z();
  constexpr T z() const;
  constexpr T& w();
  constexpr T w() const;
  constexpr T& h();
  constexpr T h() const;
};

template <typename T>
std::ostream& operator<<(std::ostream& out,const Rect5<T>& rect);

static_assert(std::is_aggregate_v<Rect5<int>>);

using Rect5f = Rect5<float>;
using Rect5i = Rect5<int>;

template <typename T>
std::ostream& operator<<(std::ostream& out,const Rect4<T>& rect) {
  return out << '{' << rect.pos << ',' << rect.size << '}';
}

template <typename T>
constexpr Rect4<T>& Rect4<T>::set(T x,T y,T w,T h) {
  pos.set(x,y);
  size.set(w,h);

  return *this;
}

template <typename T>
constexpr Rect4<T>& Rect4<T>::set(const Pos2<T>& pos,const Size2<T>& size) {
  this->pos = pos;
  this->size = size;

  return *this;
}

template <typename T>
constexpr T& Rect4<T>::x() { return pos.x; }

template <typename T>
constexpr T Rect4<T>::x() const { return pos.x; }

template <typename T>
constexpr T& Rect4<T>::y() { return pos.y; }

template <typename T>
constexpr T Rect4<T>::y() const { return pos.y; }

template <typename T>
constexpr T& Rect4<T>::w() { return size.w; }

template <typename T>
constexpr T Rect4<T>::w() const { return size.w; }

template <typename T>
constexpr T& Rect4<T>::h() { return size.h; }

template <typename T>
constexpr T Rect4<T>::h() const { return size.h; }

template <typename T>
std::ostream& operator<<(std::ostream& out,const Rect5<T>& rect) {
  return out << '{' << rect.pos << ',' << rect.size << '}';
}

template <typename T>
constexpr Rect5<T>& Rect5<T>::set(T x,T y,T w,T h) { return set(x,y,pos.z,w,h); }

template <typename T>
constexpr Rect5<T>& Rect5<T>::set(T x,T y,T z,T w,T h) {
  pos.set(x,y,z);
  size.set(w,h);

  return *this;
}

template <typename T>
constexpr Rect5<T>& Rect5<T>::set(const Pos3<T>& pos,const Size2<T>& size) {
  this->pos = pos;
  this->size = size;

  return *this;
}

template <typename T>
constexpr T& Rect5<T>::x() { return pos.x; }

template <typename T>
constexpr T Rect5<T>::x() const { return pos.x; }

template <typename T>
constexpr T& Rect5<T>::y() { return pos.y; }

template <typename T>
constexpr T Rect5<T>::y() const { return pos.y; }

template <typename T>
constexpr T& Rect5<T>::z() { return pos.z; }

template <typename T>
constexpr T Rect5<T>::z() const { return pos.z; }

template <typename T>
constexpr T& Rect5<T>::w() { return size.w; }

template <typename T>
constexpr T Rect5<T>::w() const { return size.w; }

template <typename T>
constexpr T& Rect5<T>::h() { return size.h; }

template <typename T>
constexpr T Rect5<T>::h() const { return size.h; }

namespace RectConsts {
  inline constexpr Rect4f kUnset4f{.pos = PosConsts::kUnset2f,.size = SizeConsts::kUnset2f};
  inline constexpr Rect4i kUnset4i{.pos = PosConsts::kUnset2i,.size = SizeConsts::kUnset2i};

  inline constexpr Rect5f kUnset5f{.pos = PosConsts::kUnset3f,.size = SizeConsts::kUnset2f};
  inline constexpr Rect5i kUnset5i{.pos = PosConsts::kUnset3i,.size = SizeConsts::kUnset2i};
}

} // namespace cybel

template <typename T>
struct std::formatter<cybel::Rect4<T>> : std::formatter<std::string_view> {
  auto format(const cybel::Rect4<T>& rect,auto& ctx) const {
    auto out = std::format("{{{},{}}}",rect.pos,rect.size);

    return std::formatter<std::string_view>::format(out,ctx);
  }
};

template <typename T>
struct std::formatter<cybel::Rect5<T>> : std::formatter<std::string_view> {
  auto format(const cybel::Rect5<T>& rect,auto& ctx) const {
    auto out = std::format("{{{},{}}}",rect.pos,rect.size);

    return std::formatter<std::string_view>::format(out,ctx);
  }
};

#endif
