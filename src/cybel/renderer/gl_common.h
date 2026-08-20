/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_GL_COMMON_H_
#define CYBEL_RENDERER_GL_COMMON_H_

#include "cybel/global.h"

#include "cybel/wraps/opengl.h" // IWYU pragma: export

#include <string>
#include <string_view>

namespace cybel {

namespace GlCommon {
  void clear_errors();
  std::string fetch_error_str();
  std::string fetch_error_str(GLenum error);

  GLint fetch_int(GLenum param_name,GLint fallback = -1);

  std::string_view glew_error_str(GLenum error);
}

} // namespace cybel
#endif
