/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_GLOBAL_H_
#define CYBEL_GLOBAL_H_

// IWYU pragma: always_keep

#if !(defined(CYBEL_RENDERER_GL) || defined(CYBEL_RENDERER_GLES))
  #if defined(__EMSCRIPTEN__)
    #define CYBEL_RENDERER_GLES
  #else
    #define CYBEL_RENDERER_GL
  #endif
#endif

namespace cybel {
}

#endif
