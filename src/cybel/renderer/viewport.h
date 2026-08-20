/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_VIEWPORT_H_
#define CYBEL_RENDERER_VIEWPORT_H_

#include "cybel/global.h"

#include "cybel/math/pos.h"
#include "cybel/math/size.h"

namespace cybel {

struct Viewport final {
  Size2i size{};
  Size2i target_size{};
  Size2i init_size{};

  Pos2f scale{1.0f,1.0f};
  float aspect_scale = 1.0f;
};

} // namespace cybel
#endif
