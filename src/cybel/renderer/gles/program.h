/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_GLES_PROGRAM_H_
#define CYBEL_RENDERER_GLES_PROGRAM_H_

#include "cybel/global.h"

#if defined(CYBEL_RENDERER_GLES)

#include "cybel/renderer/gles/shader.h"
#include "cybel/wraps/opengl.h"

#include <string_view>

namespace cybel::gles {

class Program final {
public:
  explicit Program(std::string_view vert_src,std::string_view frag_src);
  ~Program() noexcept;

  Program(const Program& other) = delete;
  Program& operator=(const Program& other) = delete;

  Program(Program&& other) noexcept;
  Program& operator=(Program&& other) noexcept;

  void zombify() noexcept;

  void bind();

  GLuint handle() const;

private:
  GLuint handle_ = 0;

  void attach_shader(const Shader& shader);

  void destroy() noexcept;
  void move_from(Program&& other) noexcept;
};

} // namespace cybel::gles
#endif // CYBEL_RENDERER_GLES
#endif
