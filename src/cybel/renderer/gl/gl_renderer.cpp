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

namespace cybel {

GlRenderer::GlRenderer(const Size2i& size,const Size2i& target_size,const Color4f& clear_color)
  : Renderer(size,target_size,clear_color) {
  init();
}

void GlRenderer::init() {
  glClearDepth(1.0);

  glEnable(GL_TEXTURE_2D);
  glHint(GL_PERSPECTIVE_CORRECTION_HINT,GL_NICEST);
  glShadeModel(GL_SMOOTH); // GL_SMOOTH, GL_FLAT.

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  const auto error = glGetError();

  if(error != GL_NO_ERROR) {
    throw CybelError{"Failed to init OpenGL Renderer: {}.",GlCommon::fetch_error_str(error)};
  }
}

void GlRenderer::on_gpu_context_restore(GpuContextKey key) {
  Renderer::on_gpu_context_restore(key);
  init();
}

Renderer& GlRenderer::begin_2d_scene() {
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  glOrtho(0.0,view_.size.w,view_.size.h,0.0,-5.0,5.0);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  return *this;
}

Renderer& GlRenderer::begin_3d_scene() {
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  // With (...,0.1,100.0), it had some weird clipping on the edges for 1600x900 for some reason.
  gluPerspective(45.0,static_cast<GLdouble>(view_.size.w) / view_.size.h,0.01,5.0);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  return *this;
}

Renderer& GlRenderer::begin_color(const Color4f& color) {
  glColor4f(color.r,color.g,color.b,color.a);

  return *this;
}

Renderer& GlRenderer::begin_tex(GLuint handle) {
  glEnable(GL_TEXTURE_2D);
  glBindTexture(GL_TEXTURE_2D,handle);

  return *this;
}

Renderer& GlRenderer::end_tex() {
  glBindTexture(GL_TEXTURE_2D,0); // Unbind.
  // glDisable(GL_TEXTURE_2D);

  return *this;
}

Renderer& GlRenderer::draw_quad(const Pos3i& pos,const Size2i& size) {
  CYBEL_METRICS_COUNT("Flush Draw",1);

  const auto [x1,y1,x2,y2,z] = build_dest_pos5f(pos,size);

  glBegin(GL_QUADS);
    glVertex3f(x1,y1,z);
    glVertex3f(x2,y1,z);
    glVertex3f(x2,y2,z);
    glVertex3f(x1,y2,z);
  glEnd();

  return *this;
}

Renderer& GlRenderer::draw_quad(const Pos4f& src,const Pos3i& pos,const Size2i& size) {
  CYBEL_METRICS_COUNT("Flush Draw",1);

  const auto [x1,y1,x2,y2,z] = build_dest_pos5f(pos,size);

  glBegin(GL_QUADS);
    glTexCoord2f(src.x1,src.y1); glVertex3f(x1,y1,z);
    glTexCoord2f(src.x2,src.y1); glVertex3f(x2,y1,z);
    glTexCoord2f(src.x2,src.y2); glVertex3f(x2,y2,z);
    glTexCoord2f(src.x1,src.y2); glVertex3f(x1,y2,z);
  glEnd();

  return *this;
}

void GlRenderer::translate_model_matrix(const Pos3f& pos) {
  glTranslatef(pos.x,pos.y,pos.z);
}

void GlRenderer::rotate_model_matrix(float angle,const Pos3f& axis) {
  glRotatef(angle,axis.x,axis.y,axis.z);
}

void GlRenderer::update_model_matrix() {}

void GlRenderer::push_model_matrix() {
  glPushMatrix();
}

void GlRenderer::pop_model_matrix() {
  glPopMatrix();
}

GLuint GlRenderer::gen_quad_buffers(int count) {
  return glGenLists(count);
}

void GlRenderer::delete_quad_buffers(GLuint id,int count) {
  glDeleteLists(id,count);
}

void GlRenderer::compile_quad_buffer(GLuint id,int index,const QuadBufferData& data) {
  glNewList(id + static_cast<GLuint>(index),GL_COMPILE);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D,data.tex_handle);

    glBegin(GL_QUADS);
      glNormal3f(data.normal.x,data.normal.y,data.normal.z);
      glTexCoord2f(0.0f,0.0f);
      glVertex3f(data.vertices[0].x,data.vertices[0].y,data.vertices[0].z);
      glTexCoord2f(1.0f,0.0f);
      glVertex3f(data.vertices[1].x,data.vertices[1].y,data.vertices[1].z);
      glTexCoord2f(1.0f,1.0f);
      glVertex3f(data.vertices[2].x,data.vertices[2].y,data.vertices[2].z);
      glTexCoord2f(0.0f,1.0f);
      glVertex3f(data.vertices[3].x,data.vertices[3].y,data.vertices[3].z);
    glEnd();
  glEndList();
}

void GlRenderer::draw_quad_buffer(GLuint id,int index) {
  CYBEL_METRICS_COUNT("Flush Draw",1);

  glCallList(id + static_cast<GLuint>(index));
}

} // namespace cybel
#endif // CYBEL_RENDERER_GL
