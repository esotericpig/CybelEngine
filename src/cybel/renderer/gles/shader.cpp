/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "shader.h"

#if defined(CYBEL_RENDERER_GLES)

#include "cybel/core/cybel_error.h"
#include "cybel/renderer/gl_common.h"
#include "cybel/renderer/gles/gles_util.h"
#include "cybel/text/text_util.h"

#include <utility>

namespace cybel::gles {

Shader::Shader(GLenum type,std::string_view src) {
  switch(type) {
    case GL_VERTEX_SHADER:
      type_name_ = "Vertex";
      break;
    case GL_FRAGMENT_SHADER:
      type_name_ = "Fragment";
      break;

    default:
      type_name_ = "<unknown>";
      break;
  }

  GlCommon::clear_errors();
  GLenum error = GL_NO_ERROR;

  handle_ = glCreateShader(type);
  error = glGetError();

  if(handle_ == 0 || error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to create GLES {} Shader: {}.",type_name_,GlCommon::fetch_error_str(error)};
  }

  // NOTE: For WebGL, must strip so that version is the first line, else it errors.
  src = TextUtil::strip(src);

  if(!src.starts_with("#version")) {
    destroy();
    throw CybelError{"GLES {} Shader source must start with `#version`.",type_name_};
  }

  const auto* gl_src = reinterpret_cast<const GLchar*>(src.data());
  const auto len = static_cast<GLint>(src.size());

  glShaderSource(handle_,1,&gl_src,&len);
  error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to set source of GLES {} Shader: {}.",
                     type_name_,GlCommon::fetch_error_str(error)};
  }

  glCompileShader(handle_);
  error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to compile GLES {} Shader: {}.",type_name_,GlCommon::fetch_error_str(error)};
  }

  GLint compiled = GL_FALSE;
  glGetShaderiv(handle_,GL_COMPILE_STATUS,&compiled);
  error = glGetError();

  if(compiled == GL_FALSE || error != GL_NO_ERROR) {
    const auto log = GlesUtil::fetch_info_log(InfoLogType::kShader,handle_);

    destroy();
    throw CybelError{"Failed to compile GLES {} Shader: {}.\n\n{}",
                     type_name_,GlCommon::fetch_error_str(error),log};
  }
}

Shader::~Shader() noexcept {
  destroy();
}

void Shader::destroy() noexcept {
  if(handle_ != 0) {
    glDeleteShader(handle_);
    handle_ = 0;
  }
}

Shader::Shader(Shader&& other) noexcept {
  move_from(std::move(other));
}

Shader& Shader::operator=(Shader&& other) noexcept {
  if(this != &other) {
    destroy();
    move_from(std::move(other));
  }

  return *this;
}

void Shader::move_from(Shader&& other) noexcept {
  type_name_ = std::move(other.type_name_);
  handle_ = std::exchange(other.handle_,0);
}

const std::string& Shader::type_name() const { return type_name_; }

GLuint Shader::handle() const { return handle_; }

} // namespace cybel::gles
#endif // CYBEL_RENDERER_GLES
