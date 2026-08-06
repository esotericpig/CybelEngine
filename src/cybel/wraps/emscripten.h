/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_WRAPS_EMSCRIPTEN_H_
#define CYBEL_WRAPS_EMSCRIPTEN_H_

#include "cybel/global.h"

#if defined(__EMSCRIPTEN__)

// IWYU pragma: begin_exports
#include <emscripten.h>
#include <emscripten/html5.h>
// IWYU pragma: end_exports

#endif // __EMSCRIPTEN__
#endif
