/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "gles_util.h"

#if defined(CYBEL_RENDERER_GLES)

#include "cybel/renderer/gl_common.h"

#include <cstddef>
#include <iostream>

namespace cybel::gles {

std::string GlesUtil::fetch_info_log(InfoLogType type,GLuint handle) {
  GlCommon::clear_errors();
  GLenum error = GL_NO_ERROR;

  GLint len = 0;

  // GL_INFO_LOG_LENGTH includes the null terminator.
  switch(type) {
    case InfoLogType::kShader:
      glGetShaderiv(handle,GL_INFO_LOG_LENGTH,&len);
      break;

    case InfoLogType::kProgram:
      glGetProgramiv(handle,GL_INFO_LOG_LENGTH,&len);
      break;
  }

  error = glGetError();

  if(error != GL_NO_ERROR) {
    std::cerr << "[WARN] Failed to fetch GLES " << name_of(type) << " info log length: "
              << GlCommon::fetch_error_str(error) << std::endl;
    GlCommon::clear_errors();

    return "";
  }

  if(len <= 0) { return ""; }

  std::string info_log(static_cast<std::size_t>(len),0);

  switch(type) {
    case InfoLogType::kShader:
      glGetShaderInfoLog(handle,len,nullptr,info_log.data());
      break;

    case InfoLogType::kProgram:
      glGetProgramInfoLog(handle,len,nullptr,info_log.data());
      break;
  }

  error = glGetError();

  if(error != GL_NO_ERROR) {
    std::cerr << "[WARN] Failed to fetch GLES " << name_of(type) << " info log: "
              << GlCommon::fetch_error_str(error) << std::endl;
    GlCommon::clear_errors();

    return "";
  }

  return info_log;
}

} // namespace cybel::gles
#endif // CYBEL_RENDERER_GLES
