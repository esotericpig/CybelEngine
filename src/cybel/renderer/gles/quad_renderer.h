/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_GLES_QUAD_RENDERER_H_
#define CYBEL_RENDERER_GLES_QUAD_RENDERER_H_

#include "cybel/global.h"

#if defined(CYBEL_RENDERER_GLES)

#include "cybel/gfx/color.h"
#include "cybel/math/pos.h"
#include "cybel/math/size.h"
#include "cybel/renderer/cmds/quad_command.h"
#include "cybel/renderer/cmds/quad_commands.h"
#include "cybel/renderer/gles/program.h"
#include "cybel/renderer/renderer_consts.h"
#include "cybel/wraps/opengl.h"

#include <glm/common.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <cstddef>
#include <memory>
#include <vector>

namespace cybel::gles {

class QuadRenderer final {
public:
  QuadRenderer();
  ~QuadRenderer() noexcept;

  QuadRenderer(const QuadRenderer& other) = delete;
  QuadRenderer& operator=(const QuadRenderer& other) = delete;

  QuadRenderer(QuadRenderer&& other) noexcept;
  QuadRenderer& operator=(QuadRenderer&& other) noexcept;

  void on_gpu_context_loss();
  void on_gpu_context_restore();
  void on_gpu_gfx_reload();

  void bind();

  void draw_quad(const glm::mat4& model_matrix,const Pos3f& pos,const Size2f& size,const Color4f& color,
                 const Pos4f& uv_bounds = RendererConsts::kFullUvBounds,float tex_index = -1.0f);

  void draw_texture(const glm::mat4& model_matrix,GLuint tex_handle,const Pos3f& pos,const Size2f& size,
                    const Color4f& tint,const Pos4f& uv_bounds);

  GLuint gen_quad_commands(int count);
  void delete_quad_commands(GLuint id);
  void compile_quad_command(GLuint id,int index,const QuadCommand& quad);
  void draw_quad_command(const glm::mat4& model_matrix,GLuint id,int index,const Color4f& color);

  void flush_draws();

  void set_projection_matrix(const glm::mat4& matrix);

private:
  struct Vertex final {
    // Order of vars is from largest to smallest size, to reduce padding.

    glm::vec4 color{1.0f};
    glm::vec3 pos{};
    glm::vec2 tex_coord{};
    float tex_index{};
  };

  static constexpr auto kMaxVertexCount = 4 * RendererConsts::kMaxBatchCount;
  static constexpr auto kMaxIndexCount = 6 * RendererConsts::kMaxBatchCount;
  static constexpr float kVertexPosW = 1.0f;

  std::size_t max_tex_count_{};

  std::unique_ptr<Program> prog_{};
  GLint uni_matrix_loc_ = -1;
  GLint uni_textures_loc_ = -1;

  GLuint vao_ = 0; /// Vertex Array Object.
  GLuint vbo_ = 0; /// Vertex Buffer Object.
  GLuint ibo_ = 0; /// Index (Element) Buffer Object.

  std::vector<Vertex> vertex_batch_{};
  std::size_t vertex_batch_count_ = 0;
  std::vector<GLuint> tex_handles_{};
  std::size_t tex_handle_count_ = 0;

  QuadCommands quad_commands_{};

  void reinit();
  void reinit_prog();
  void reinit_vao();
  void reinit_vbo();
  void reinit_ibo();
  void reinit_vertex_attrs();

  void destroy() noexcept;
  void move_from(QuadRenderer&& other) noexcept;

  void flush_draws_if_vertex_batch_full();
  void push_vertex(const Vertex& vertex);

  /// @return the texture's index.
  float fetch_or_add_texture(GLuint tex_handle);
};

inline void QuadRenderer::push_vertex(const Vertex& vertex) {
  vertex_batch_[vertex_batch_count_++] = vertex;
}

} // namespace cybel::gles
#endif // CYBEL_RENDERER_GLES
#endif
