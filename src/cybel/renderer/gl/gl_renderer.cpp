/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024-2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "gl_renderer.h"

#if defined(CYBEL_RENDERER_GL)

#include "cybel/core/cybel_error.h"
#include "cybel/metrics/metric_man.h"
#include "cybel/renderer/gl_common.h"
#include "cybel/renderer/viewport.h"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iterator>

namespace cybel::gl {

Renderer::Renderer(const Size2i& size,const Size2i& target_size,const Color4f& clear_color)
  : cybel::Renderer{size,target_size,clear_color} {
  reinit();
}

void Renderer::reinit() {
  GlCommon::clear_errors();
  GLenum error = GL_NO_ERROR;

  glEnable(GL_TEXTURE_2D);
  glHint(GL_PERSPECTIVE_CORRECTION_HINT,GL_NICEST);
  glShadeModel(GL_SMOOTH); // GL_SMOOTH, GL_FLAT.

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glClearDepth(1.0);

  error = glGetError();

  if(error != GL_NO_ERROR) {
    throw CybelError{"Failed to init GL Renderer: {}.",GlCommon::fetch_error_str(error)};
  }
}

void Renderer::on_gpu_context_restore(GpuContextKey key) {
  cybel::Renderer::on_gpu_context_restore(key);
  reinit();
}

cybel::Renderer& Renderer::begin_2d_scene() {
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  glOrtho(0.0,view().size.w,view().size.h,0.0,-5.0,5.0);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  return *this;
}

cybel::Renderer& Renderer::begin_3d_scene() {
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  const auto view_h = std::max(view().size.h,1);

  // With (...,0.1,100.0), it had some weird clipping on the edges for 1600x900 for some reason.
  gluPerspective(45.0,static_cast<GLdouble>(view().size.w) / view_h,0.01,5.0);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  return *this;
}

cybel::Renderer& Renderer::begin_color(const Color4f& color) {
  cybel::Renderer::begin_color(color);
  glColor4f(color.r,color.g,color.b,color.a);

  return *this;
}

cybel::Renderer& Renderer::end_color() {
  cybel::Renderer::end_color();
  glColor4f(color_.r,color_.g,color_.b,color_.a);

  return *this;
}

cybel::Renderer& Renderer::draw_quad(const Pos5f& bounds) {
  CYBEL_METRICS_COUNT("Flush Draw",1);

  const auto [x1,y1,x2,y2,z] = bounds;

  glBegin(GL_QUADS);
    glVertex3f(x1,y1,z);
    glVertex3f(x2,y1,z);
    glVertex3f(x2,y2,z);
    glVertex3f(x1,y2,z);
  glEnd();

  return *this;
}

cybel::Renderer& Renderer::draw_quad(const Pos4f& src,const Pos5f& bounds) {
  CYBEL_METRICS_COUNT("Flush Draw",1);

  const auto [t_x1,t_y1,t_x2,t_y2] = src;
  const auto [x1,y1,x2,y2,z] = bounds;

  glBegin(GL_QUADS);
    glTexCoord2f(t_x1,t_y1); glVertex3f(x1,y1,z);
    glTexCoord2f(t_x2,t_y1); glVertex3f(x2,y1,z);
    glTexCoord2f(t_x2,t_y2); glVertex3f(x2,y2,z);
    glTexCoord2f(t_x1,t_y2); glVertex3f(x1,y2,z);
  glEnd();

  return *this;
}

cybel::Renderer& Renderer::begin_texture(GLuint handle) {
  cybel::Renderer::begin_texture(handle);

  glEnable(GL_TEXTURE_2D);
  glBindTexture(GL_TEXTURE_2D,handle);

  return *this;
}

cybel::Renderer& Renderer::end_texture() {
  cybel::Renderer::end_texture();

  glBindTexture(GL_TEXTURE_2D,0); // Unbind.
  //glDisable(GL_TEXTURE_2D);

  return *this;
}

void Renderer::translate_model_matrix(const Pos3f& pos) {
  glTranslatef(pos.x,pos.y,pos.z);
}

void Renderer::rotate_model_matrix(float angle_degrees,const Pos3f& axis) {
  glRotatef(angle_degrees,axis.x,axis.y,axis.z);
}

void Renderer::push_model_matrix() {
  glPushMatrix();
}

void Renderer::pop_model_matrix() {
  glPopMatrix();
}

GLuint Renderer::gen_quad_commands(int count) {
  return glGenLists(count);
}

void Renderer::delete_quad_commands(GLuint id,int count) {
  glDeleteLists(id,count);
}

void Renderer::compile_quad_command(GLuint id,int index,const QuadCommand& quad) {
  assert(std::size(quad.tex_coords) >= 4);
  assert(std::size(quad.vertices) >= 4);

  glNewList(id + static_cast<GLuint>(index),GL_COMPILE);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D,quad.tex_handle);

    glBegin(GL_QUADS);
      glNormal3f(quad.normal.x,quad.normal.y,quad.normal.z);

      for(std::size_t i = 0; i < 4; ++i) {
        const auto& t = quad.tex_coords[i];
        const auto& v = quad.vertices[i];

        glTexCoord2f(t.x,t.y);
        glVertex3f(v.x,v.y,v.z);
      }
    glEnd();
  glEndList();
}

void Renderer::draw_quad_command(GLuint id,int index) {
  CYBEL_METRICS_COUNT("Flush Draw",1);

  glCallList(id + static_cast<GLuint>(index));
}

void Renderer::flush_draws() {
}

} // namespace cybel::gl
#endif // CYBEL_RENDERER_GL
