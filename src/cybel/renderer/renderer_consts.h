/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_RENDERER_CONSTS_H_
#define CYBEL_RENDERER_RENDERER_CONSTS_H_

#include "cybel/global.h"

#include "cybel/math/pos.h"

#include <cstddef>

namespace cybel {

namespace RendererConsts {
  inline constexpr std::size_t kMaxBatchCount = 4'096;
  inline constexpr Pos4f kFullUvBounds{.x1 = 0.0f,.y1 = 0.0f,.x2 = 1.0f,.y2 = 1.0f};
}

} // namespace cybel
#endif
