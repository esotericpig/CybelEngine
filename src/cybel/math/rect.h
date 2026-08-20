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

#include <ostream>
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

static_assert(std::is_aggregate_v<Rect4<int>>);

using Rect4f = Rect4<float>;
using Rect4i = Rect4<int>;

template <typename T>
std::ostream& operator<<(std::ostream& out,const Rect4<T>& rect) {
  return out << "{(" << rect.x << ',' << rect.y << ")," << rect.w << 'x' << rect.h << '}';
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

} // namespace cybel
#endif
