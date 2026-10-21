/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024-2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_GL_RENDERER_H_
#define CYBEL_RENDERER_GL_RENDERER_H_

#include "cybel/global.h"

#if defined(CYBEL_RENDERER_GL)

#include "cybel/assets/asset_man.h"
#include "cybel/gfx/color.h"
#include "cybel/math/pos.h"
#include "cybel/math/size.h"
#include "cybel/renderer/cmds/quad_command.h"
#include "cybel/renderer/gpu_context_key.h"
#include "cybel/renderer/renderer.h"
#include "cybel/wraps/opengl.h"

namespace cybel::gl {

class Renderer final : public cybel::Renderer {
public:
  explicit Renderer(AssetMan& assets,const Size2i& size,const Size2i& target_size,const Color4f& clear_color);

  void on_gpu_context_restore(GpuContextKey) override;

  cybel::Renderer& begin_2d_scene() override;
  cybel::Renderer& begin_3d_scene() override;

  cybel::Renderer& begin_color(const Color4f& color) override;
  cybel::Renderer& end_color() override;

  void translate_model_matrix(const Pos3f& pos) override;
  void rotate_model_matrix(float angle_degrees,const Pos3f& axis) override;
  void push_model_matrix() override;
  void pop_model_matrix() override;

  GLuint gen_quad_commands(int count) override;
  void delete_quad_commands(GLuint id,int count) override;
  void compile_quad_command(GLuint id,int index,const QuadCommand& quad) override;
  void draw_quad_command(GLuint id,int index) override;

  void flush_draws() override;

protected:
  void draw_quad_raw(const Pos3f& pos,const Size2f& size,const Color4f& color) override;

  void draw_texture_raw(GLuint handle,const Pos3f& pos,const Size2f& size,const Color4f& tint,
                        const Pos4f& uv_bounds) override;

private:
  void reinit();
};

} // namespace cybel::gl
#endif // CYBEL_RENDERER_GL
#endif
