/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_CMDS_QUAD_COMMAND_H_
#define CYBEL_RENDERER_CMDS_QUAD_COMMAND_H_

#include "cybel/global.h"

#include "cybel/math/pos.h"
#include "cybel/wraps/opengl.h"

namespace cybel {

struct QuadCommand final {
  // Order of vars is from largest to smallest size, to reduce padding.

  Pos3f vertices[4] {};
  Pos2f tex_coords[4] {
    Pos2f{0.0f,0.0f},
    Pos2f{1.0f,0.0f},
    Pos2f{1.0f,1.0f},
    Pos2f{0.0f,1.0f},
  };
  Pos3f normal{};
  GLuint tex_handle = 0;
};

} // namespace cybel
#endif
