/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "renderer.h"

#if defined(CYBEL_RENDERER_GLES)

#include "cybel/core/cybel_error.h"
#include "cybel/renderer/gl_common.h"
#include "cybel/renderer/viewport.h"

// - https://github.com/g-truc/glm/blob/master/manual.md#-12-using-separated-headers
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <algorithm>

namespace cybel::gles {

Renderer::Renderer(AssetMan& assets,const Size2i& size,const Size2i& target_size,const Color4f& clear_color)
  : cybel::Renderer{assets,size,target_size,clear_color} {
  model_matrix_stack_.reserve(4);

  reinit();
}

void Renderer::reinit() {
  GlCommon::clear_errors();
  GLenum error = GL_NO_ERROR;

  quad_renderer_.bind();
  sync_size(); // Init matrices.

  glDepthRangef(0.0f,1.0f);
  glClearDepthf(1.0f);

  error = glGetError();

  if(error != GL_NO_ERROR) {
    throw CybelError{"Failed to init GLES Renderer: {}.",GlCommon::fetch_error_str(error)};
  }
}

void Renderer::on_gpu_context_loss(GpuContextKey key) {
  cybel::Renderer::on_gpu_context_loss(key);
  quad_renderer_.on_gpu_context_loss();
}

void Renderer::on_gpu_context_restore(GpuContextKey key) {
  cybel::Renderer::on_gpu_context_restore(key);
  quad_renderer_.on_gpu_context_restore();

  reinit();
}

void Renderer::on_gpu_gfx_reload(GpuContextKey key) {
  cybel::Renderer::on_gpu_gfx_reload(key);
  quad_renderer_.on_gpu_gfx_reload();
}

void Renderer::resize(const Size2i& size) {
  cybel::Renderer::resize(size);

  const auto w = view().size.w;
  const auto h = std::max(view().size.h,1.0f);

  ortho_matrix_ = glm::ortho(0.0f,w,h,0.0f,-5.0f,5.0f);
  perspective_matrix_ = glm::perspective(glm::radians(45.0f),w / h,0.01f,5.0f);
}

cybel::Renderer& Renderer::begin_2d_scene() {
  set_projection_matrix(ortho_matrix_);
  model_matrix_ = GlesUtil::kIdentityMatrix;

  return *this;
}

cybel::Renderer& Renderer::begin_3d_scene() {
  set_projection_matrix(perspective_matrix_);
  model_matrix_ = GlesUtil::kIdentityMatrix;

  return *this;
}

void Renderer::draw_quad_raw(const Pos3f& pos,const Size2f& size,const Color4f& color) {
  quad_renderer_.draw_quad(model_matrix_,pos,size,color);
}

void Renderer::draw_texture_raw(GLuint handle,const Pos3f& pos,const Size2f& size,const Color4f& tint,
                                const Pos4f& uv_bounds) {
  quad_renderer_.draw_texture(model_matrix_,handle,pos,size,tint,uv_bounds);
}

void Renderer::translate_model_matrix(const Pos3f& pos) {
  model_matrix_ = translate(model_matrix_,glm::vec3(pos.x,pos.y,pos.z));
}

void Renderer::rotate_model_matrix(float angle_degrees,const Pos3f& axis) {
  model_matrix_ = rotate(model_matrix_,glm::radians(angle_degrees),glm::vec3(axis.x,axis.y,axis.z));
}

void Renderer::push_model_matrix() {
  model_matrix_stack_.push_back(model_matrix_);
}

void Renderer::pop_model_matrix() {
  if(model_matrix_stack_.empty()) { return; }

  model_matrix_ = model_matrix_stack_.back();
  model_matrix_stack_.pop_back();

  update_model_matrix();
}

GLuint Renderer::gen_quad_commands(int count) {
  return quad_renderer_.gen_quad_commands(count);
}

void Renderer::delete_quad_commands(GLuint id,[[maybe_unused]] int count) {
  quad_renderer_.delete_quad_commands(id);
}

void Renderer::compile_quad_command(GLuint id,int index,const QuadCommand& quad) {
  quad_renderer_.compile_quad_command(id,index,quad);
}

void Renderer::draw_quad_command(GLuint id,int index) {
  quad_renderer_.draw_quad_command(model_matrix_,id,index,color());
}

void Renderer::flush_draws() {
  quad_renderer_.flush_draws();
}

void Renderer::set_projection_matrix(const glm::mat4& matrix) {
  if(matrix == projection_matrix_) { return; }

  flush_draws();

  projection_matrix_ = matrix;
  quad_renderer_.set_projection_matrix(projection_matrix_);
}

} // namespace cybel::gles
#endif // CYBEL_RENDERER_GLES
