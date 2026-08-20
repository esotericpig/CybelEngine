/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "program.h"

#if defined(CYBEL_RENDERER_GLES)

#include "cybel/core/cybel_error.h"
#include "cybel/renderer/gl_common.h"
#include "cybel/renderer/gles/gles_util.h"
#include "cybel/renderer/gles/shader.h"

#include <utility>

namespace cybel::gles {

Program::Program(std::string_view vert_src,std::string_view frag_src) {
  const Shader vert_shader{GL_VERTEX_SHADER,vert_src};
  const Shader frag_shader{GL_FRAGMENT_SHADER,frag_src};

  GlCommon::clear_errors();
  GLenum error = GL_NO_ERROR;

  handle_ = glCreateProgram();
  error = glGetError();

  if(handle_ == 0 || error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to create GLES Program: {}.",GlCommon::fetch_error_str(error)};
  }

  attach_shader(vert_shader);
  attach_shader(frag_shader);

  glLinkProgram(handle_);
  error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to link GLES Program: {}.",GlCommon::fetch_error_str(error)};
  }

  GLint linked = GL_FALSE;
  glGetProgramiv(handle_,GL_LINK_STATUS,&linked);
  error = glGetError();

  if(linked == GL_FALSE || error != GL_NO_ERROR) {
    const auto log = GlesUtil::fetch_info_log(InfoLogType::kProgram,handle_);

    destroy();
    throw CybelError{"Failed to link GLES Program: {}.\n\n{}",GlCommon::fetch_error_str(error),log};
  }
}

void Program::attach_shader(const Shader& shader) {
  GlCommon::clear_errors();
  GLenum error = GL_NO_ERROR;

  glAttachShader(handle_,shader.handle());
  error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to attach GLES {} Shader to Program: {}.",
                     shader.type_name(),GlCommon::fetch_error_str(error)};
  }
}

Program::~Program() noexcept {
  destroy();
}

void Program::destroy() noexcept {
  if(handle_ != 0) {
    glDeleteProgram(handle_);
    handle_ = 0;
  }
}

void Program::zombify() noexcept {
  handle_ = 0;
}

Program::Program(Program&& other) noexcept {
  move_from(std::move(other));
}

Program& Program::operator=(Program&& other) noexcept {
  if(this != &other) {
    destroy();
    move_from(std::move(other));
  }

  return *this;
}

void Program::move_from(Program&& other) noexcept {
  handle_ = std::exchange(other.handle_,0);
}

void Program::bind() {
  GlCommon::clear_errors();
  GLenum error = GL_NO_ERROR;

  glUseProgram(handle_);
  error = glGetError();

  if(error != GL_NO_ERROR) {
    throw CybelError{"Failed to bind GLES Program: {}.",GlCommon::fetch_error_str(error)};
  }
}

GLuint Program::handle() const { return handle_; }

} // namespace cybel::gles
#endif // CYBEL_RENDERER_GLES
