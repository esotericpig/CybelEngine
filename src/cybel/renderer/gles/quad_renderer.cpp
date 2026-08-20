/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "quad_renderer.h"

#if defined(CYBEL_RENDERER_GLES)

#include "cybel/core/cybel_error.h"
#include "cybel/metrics/metric_man.h"
#include "cybel/renderer/gl_common.h"
#include "cybel/renderer/gles/gles_util.h"
#include "cybel/text/text_util.h"

#include <glm/gtc/type_ptr.hpp>

#include <algorithm>
#include <cassert>
#include <iterator>
#include <string>
#include <string_view>
#include <utility>

namespace cybel::gles {

QuadRenderer::QuadRenderer() {
  vertex_batch_.reserve(kMaxVertexCount);

  reinit();
}

void QuadRenderer::reinit() {
  GlCommon::clear_errors();
  GLenum error = GL_NO_ERROR;

  max_tex_count_ = static_cast<std::size_t>(std::max(GlCommon::fetch_int(GL_MAX_TEXTURE_IMAGE_UNITS),8));

  tex_handles_.resize(max_tex_count_);
  tex_handle_count_ = 0;
  quad_commands_.clear();

  reinit_prog();
  reinit_vao();
  reinit_vbo();
  reinit_ibo();
  reinit_vertex_attrs();
  glBindVertexArray(0); // Unbind VAO.

  error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to init GLES QuadRenderer: {}.",GlCommon::fetch_error_str(error)};
  }
}

void QuadRenderer::reinit_prog() {
  assert(max_tex_count_ >= 1);

  constexpr std::string_view vert_src = R"(
    #version 300 es
    precision highp float; // Best for positions & physics.

    uniform mat4 uni_matrix;

    layout(location = 0) in vec4 attr_color;
    layout(location = 1) in vec3 attr_pos;
    layout(location = 2) in vec2 attr_tex_coord;
    layout(location = 3) in float attr_tex_index;

    out vec4 vert_color;
    out vec2 vert_tex_coord;
    flat out int vert_tex_index;

    void main() {
      gl_Position = uni_matrix * vec4(attr_pos,1.0);

      vert_color = attr_color;
      vert_tex_coord = attr_tex_coord;
      vert_tex_index = int(attr_tex_index);
    }
  )";
  constexpr std::string_view frag_src_fmt = R"(
    #version 300 es
    precision mediump float; // Best for colors, normals, & general math.

    #define MAX_TEXTURES {}

    uniform sampler2D uni_textures[MAX_TEXTURES];

    in vec4 vert_color;
    in vec2 vert_tex_coord;
    flat in int vert_tex_index;

    layout(location = 0) out vec4 frag_color;

    // HACK: In WebGL 2.0 (GLES 3.0), can't subscript sampler arrays with non-constants.
    vec4 uni_tex_color(int index) {{
      switch(index) {{
        {}
      }}

      return vec4(1.0); // Fall back to white for non-textured quads.
    }}

    void main() {{
      frag_color = vert_color * uni_tex_color(int(vert_tex_index));

      // Old code idea that I want to save.
      //frag_color = mix(vert_color,uni_tex_color(int(vert_tex_index)) * vert_color,float(use_tex));
    }}
  )";

  std::string uni_tex_color_cases{};

  for(std::size_t i = 0; i < max_tex_count_; ++i) {
    uni_tex_color_cases += TextUtil::fmt("case {}: return texture(uni_textures[{}],vert_tex_coord);\n",i,i);
  }

  const auto frag_src = TextUtil::fmt(frag_src_fmt,max_tex_count_,uni_tex_color_cases);

  prog_ = std::make_unique<Program>(vert_src,frag_src);
  uni_matrix_loc_ = glGetUniformLocation(prog_->handle(),"uni_matrix");
  uni_textures_loc_ = glGetUniformLocation(prog_->handle(),"uni_textures");

  const auto error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to init GLES QuadRenderer Program: {}.",GlCommon::fetch_error_str(error)};
  }
}

void QuadRenderer::reinit_vao() {
  glGenVertexArrays(1,&vao_);
  glBindVertexArray(vao_);

  const auto error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to init GLES QuadRenderer VAO: {}.",GlCommon::fetch_error_str(error)};
  }
}

void QuadRenderer::reinit_vbo() {
  glGenBuffers(1,&vbo_);
  glBindBuffer(GL_ARRAY_BUFFER,vbo_);

  // Using DYNAMIC since the data will be "modified repeatedly and used many times."
  // - https://registry.khronos.org/OpenGL-Refpages/es3.0/html/glBufferData.xhtml
  glBufferData(GL_ARRAY_BUFFER,kMaxVertexCount * sizeof(Vertex),nullptr,GL_DYNAMIC_DRAW);

  const auto error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to init GLES QuadRenderer VBO: {}.",GlCommon::fetch_error_str(error)};
  }
}

void QuadRenderer::reinit_ibo() {
  glGenBuffers(1,&ibo_);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ibo_);

  std::vector<GLuint> index_batch(kMaxIndexCount);

  for(GLuint i = 0,offset = 0; i < kMaxIndexCount; offset += 4) {
    // Top-right triangle.
    index_batch[i++] = offset + 0;
    index_batch[i++] = offset + 1;
    index_batch[i++] = offset + 2;

    // Bottom-left triangle.
    index_batch[i++] = offset + 2;
    index_batch[i++] = offset + 3;
    index_batch[i++] = offset + 0;
  }

  // Using STATIC since the indices will be "modified once and used many times."
  // - https://registry.khronos.org/OpenGL-Refpages/es3.0/html/glBufferData.xhtml
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,static_cast<GLsizeiptr>(index_batch.size() * sizeof(GLuint)),
               index_batch.data(),GL_STATIC_DRAW);

  const auto error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to init GLES QuadRenderer IBO: {}.",GlCommon::fetch_error_str(error)};
  }
}

void QuadRenderer::reinit_vertex_attrs() {
  constexpr GLsizei stride = sizeof(Vertex);
  GLuint index = 0;

  glEnableVertexAttribArray(index);
  glVertexAttribPointer(index++,glm::vec4::length(),GL_FLOAT,GL_FALSE,stride,
                        reinterpret_cast<const void*>(offsetof(Vertex,color)));

  glEnableVertexAttribArray(index);
  glVertexAttribPointer(index++,glm::vec3::length(),GL_FLOAT,GL_FALSE,stride,
                        reinterpret_cast<const void*>(offsetof(Vertex,pos)));

  glEnableVertexAttribArray(index);
  glVertexAttribPointer(index++,glm::vec2::length(),GL_FLOAT,GL_FALSE,stride,
                        reinterpret_cast<const void*>(offsetof(Vertex,tex_coord)));

  glEnableVertexAttribArray(index);
  glVertexAttribPointer(index++,1,GL_FLOAT,GL_FALSE,stride,
                        reinterpret_cast<const void*>(offsetof(Vertex,tex_index)));

  const auto error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to init GLES QuadRenderer Vertex attributes: {}.",
                     GlCommon::fetch_error_str(error)};
  }
}

QuadRenderer::~QuadRenderer() noexcept {
  destroy();
}

void QuadRenderer::destroy() noexcept {
  // The delete funcs auto-unbind if bound.
  if(ibo_ != 0) {
    glDeleteBuffers(1,&ibo_);
    ibo_ = 0;
  }
  if(vbo_ != 0) {
    glDeleteBuffers(1,&vbo_);
    vbo_ = 0;
  }
  if(vao_ != 0) {
    glDeleteVertexArrays(1,&vao_);
    vao_ = 0;
  }
}

QuadRenderer::QuadRenderer(QuadRenderer&& other) noexcept {
  move_from(std::move(other));
}

QuadRenderer& QuadRenderer::operator=(QuadRenderer&& other) noexcept {
  if(this != &other) {
    destroy();
    move_from(std::move(other));
  }

  return *this;
}

void QuadRenderer::move_from(QuadRenderer&& other) noexcept {
  max_tex_count_ = other.max_tex_count_;

  prog_ = std::move(other.prog_);
  uni_matrix_loc_ = std::exchange(other.uni_matrix_loc_,-1);
  uni_textures_loc_ = std::exchange(other.uni_textures_loc_,-1);

  vao_ = std::exchange(other.vao_,0);
  vbo_ = std::exchange(other.vbo_,0);
  ibo_ = std::exchange(other.ibo_,0);

  vertex_batch_ = std::move(other.vertex_batch_);
  tex_handles_ = std::move(other.tex_handles_);
  tex_handle_count_ = std::exchange(other.tex_handle_count_,0);

  quad_commands_ = std::move(other.quad_commands_);
}

void QuadRenderer::on_gpu_context_loss() {
  prog_->zombify();

  vao_ = 0;
  vbo_ = 0;
  ibo_ = 0;
}

void QuadRenderer::on_gpu_context_restore() {
  reinit();
}

void QuadRenderer::on_gpu_gfx_reload() {
  tex_handle_count_ = 0;
}

void QuadRenderer::bind() {
  prog_->bind();
  set_view_projection_matrix(GlesUtil::kIdentityMatrix);

  std::vector<GLint> uni_textures(max_tex_count_);

  for(std::size_t i = 0; i < uni_textures.size(); ++i) {
    uni_textures[i] = static_cast<GLint>(i); // GL_TEXTURE0, etc.
  }

  glUniform1iv(uni_textures_loc_,static_cast<GLsizei>(uni_textures.size()),uni_textures.data());

  glBindVertexArray(vao_);
  glBindBuffer(GL_ARRAY_BUFFER,vbo_);
}

void QuadRenderer::draw_texture(const glm::mat4& model_matrix,GLuint tex_handle,const Pos5f& bounds,
                                const Color4f& color,const Pos4f& src_bounds) {
  draw_quad(model_matrix,bounds,color,src_bounds,fetch_or_add_texture(tex_handle));
}

void QuadRenderer::draw_quad(const glm::mat4& model_matrix,const Pos5f& bounds,const Color4f& color,
                             const Pos4f& src_bounds,float tex_index) {
  flush_draws_if_vertices_full();

  const glm::vec4 vert_color{color.r,color.g,color.b,color.a};

  vertex_batch_.push_back(Vertex{
    .color = vert_color,
    .pos = model_matrix * glm::vec4{bounds.x1,bounds.y1,bounds.z,kVertexPosW},
    .tex_coord = {src_bounds.x1,src_bounds.y1},
    .tex_index = tex_index,
  });
  vertex_batch_.push_back(Vertex{
    .color = vert_color,
    .pos = model_matrix * glm::vec4{bounds.x2,bounds.y1,bounds.z,kVertexPosW},
    .tex_coord = {src_bounds.x2,src_bounds.y1},
    .tex_index = tex_index,
  });
  vertex_batch_.push_back(Vertex{
    .color = vert_color,
    .pos = model_matrix * glm::vec4{bounds.x2,bounds.y2,bounds.z,kVertexPosW},
    .tex_coord = {src_bounds.x2,src_bounds.y2},
    .tex_index = tex_index,
  });
  vertex_batch_.push_back(Vertex{
    .color = vert_color,
    .pos = model_matrix * glm::vec4{bounds.x1,bounds.y2,bounds.z,kVertexPosW},
    .tex_coord = {src_bounds.x1,src_bounds.y2},
    .tex_index = tex_index,
  });
}

GLuint QuadRenderer::gen_quad_commands(int count) {
  return quad_commands_.gen_quad_commands(count);
}

void QuadRenderer::delete_quad_commands(GLuint id) {
  quad_commands_.delete_quad_commands(id);
}

void QuadRenderer::compile_quad_command(GLuint id,int index,const QuadCommand& quad) {
  quad_commands_.compile_quad_command(id,index,quad);
}

void QuadRenderer::draw_quad_command(const glm::mat4& model_matrix,GLuint id,int index,
                                     const Color4f& color) {
  flush_draws_if_vertices_full();

  const auto* quad = quad_commands_.quad_command(id,index);
  if(!quad) { return; }

  assert(std::size(quad->vertices) >= 4);
  assert(std::size(quad->tex_coords) >= 4);

  const glm::vec4 vert_color{color.r,color.g,color.b,color.a};
  const float vert_tex_index = fetch_or_add_texture(quad->tex_handle);

  for(std::size_t i = 0; i < 4; ++i) {
    const auto& vert_pos = quad->vertices[i];
    const auto& vert_tex_coord = quad->tex_coords[i];

    vertex_batch_.push_back(Vertex{
      .color = vert_color,
      .pos = model_matrix * glm::vec4{vert_pos.x,vert_pos.y,vert_pos.z,kVertexPosW},
      .tex_coord = {vert_tex_coord.x,vert_tex_coord.y},
      .tex_index = vert_tex_index,
    });
  }
}

void QuadRenderer::flush_draws_if_vertices_full() {
  if(vertex_batch_.size() >= kMaxVertexCount) {
    flush_draws();
  }
}

void QuadRenderer::flush_draws() {
  if(vertex_batch_.empty()) { return; }

  CYBEL_METRICS_COUNT("Flush Draw",1);

  glBufferSubData(GL_ARRAY_BUFFER,0,static_cast<GLsizeiptr>(vertex_batch_.size() * sizeof(Vertex)),
                  vertex_batch_.data());
  glDrawElements(GL_TRIANGLES,static_cast<GLsizei>(vertex_batch_.size() / 4 * 6),GL_UNSIGNED_INT,nullptr);

  vertex_batch_.clear();
}

void QuadRenderer::set_view_projection_matrix(const glm::mat4& matrix) {
  glUniformMatrix4fv(uni_matrix_loc_,1,GL_FALSE,value_ptr(matrix));
}

float QuadRenderer::fetch_or_add_texture(GLuint tex_handle) {
  if(tex_handle_count_ >= tex_handles_.size()) {
    flush_draws();
    tex_handle_count_ = 0;
  }

  // First, try to find the texture.
  // - Because `max_tex_count_` is usually <=32, this is probably faster than a hash map.
  for(std::size_t i = 0; i < tex_handle_count_; ++i) {
    if(tex_handles_[i] == tex_handle) {
      return static_cast<float>(i);
    }
  }

  const auto tex_index = tex_handle_count_++;
  tex_handles_[tex_index] = tex_handle;

  glActiveTexture(static_cast<GLenum>(GL_TEXTURE0 + tex_index));
  glBindTexture(GL_TEXTURE_2D,tex_handle);

  return static_cast<float>(tex_index);
}

} // namespace cybel::gles
#endif // CYBEL_RENDERER_GLES
