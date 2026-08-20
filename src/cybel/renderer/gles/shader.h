/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_GLES_SHADER_H_
#define CYBEL_RENDERER_GLES_SHADER_H_

#include "cybel/global.h"

#if defined(CYBEL_RENDERER_GLES)

#include "cybel/wraps/opengl.h"

#include <string>
#include <string_view>

namespace cybel::gles {

class Shader final {
public:
  explicit Shader(GLenum type,std::string_view src);
  ~Shader() noexcept;

  Shader(const Shader& other) = delete;
  Shader& operator=(const Shader& other) = delete;

  Shader(Shader&& other) noexcept;
  Shader& operator=(Shader&& other) noexcept;

  const std::string& type_name() const;

  GLuint handle() const;

private:
  std::string type_name_{};
  GLuint handle_ = 0;

  void destroy() noexcept;
  void move_from(Shader&& other) noexcept;
};

} // namespace cybel::gles
#endif // CYBEL_RENDERER_GLES
#endif
