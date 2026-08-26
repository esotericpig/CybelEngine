/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "color_stack.h"

#include "cybel/core/algo_util.h"

namespace cybel {

ColorStack::ColorStack()
  : stack_(4) {
  reset(ColorConsts::kUnset);
}

void ColorStack::reset(const Color4f& color) {
  stack_[0] = color;
  index_ = 0;
}

void ColorStack::push(const Color4f& color) {
  ++index_;
  AlgoUtil::grow_for_index(stack_,index_);

  stack_[index_] = color;
}

void ColorStack::pop() {
  if(index_ > 0) {
    --index_;
  }
}

Color4f& ColorStack::top() { return stack_[index_]; }

const Color4f& ColorStack::top() const { return stack_[index_]; }

Color4f& ColorStack::peek() {
  const auto i = (index_ > 0) ? (index_ - 1) : 0;

  return stack_[i];
}

const Color4f& ColorStack::peek() const {
  const auto i = (index_ > 0) ? (index_ - 1) : 0;

  return stack_[i];
}

} // namespace cybel
