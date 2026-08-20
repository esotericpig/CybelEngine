/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_GLES_GLES_UTIL_H_
#define CYBEL_RENDERER_GLES_GLES_UTIL_H_

#include "cybel/global.h"

#if defined(CYBEL_RENDERER_GLES)

#include "cybel/wraps/opengl.h"

#include <glm/common.hpp>
#include <glm/mat4x4.hpp>

#include <string>

namespace cybel::gles {

enum class InfoLogType { kShader,kProgram };

constexpr const char* name_of(InfoLogType type);

namespace GlesUtil {
  inline constexpr glm::mat4 kIdentityMatrix{1.0f};

  std::string fetch_info_log(InfoLogType type,GLuint handle);
}

constexpr const char* name_of(InfoLogType type) {
  using enum InfoLogType;

  switch(type) {
    case kShader: return "Shader";
    case kProgram: return "Program";
  }

  return "<unknown>";
}

} // namespace cybel::gles
#endif // CYBEL_RENDERER_GLES
#endif
