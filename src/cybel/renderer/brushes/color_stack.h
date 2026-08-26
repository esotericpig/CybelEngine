/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_BRUSHES_COLOR_STACK_H_
#define CYBEL_RENDERER_BRUSHES_COLOR_STACK_H_

#include "cybel/global.h"

#include "cybel/gfx/color.h"

#include <cstddef>
#include <vector>

namespace cybel {

class ColorStack final {
public:
  ColorStack();

  void reset(const Color4f& color);
  void push(const Color4f& color);
  void pop();

  Color4f& top();
  const Color4f& top() const;
  Color4f& peek();
  const Color4f& peek() const;

private:
  std::vector<Color4f> stack_{};
  std::size_t index_ = 0;
};

} // namespace cybel
#endif
