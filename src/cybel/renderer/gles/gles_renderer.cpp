/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "gles_renderer.h"

#if defined(CYBEL_RENDERER_GLES)

#include "cybel/core/cybel_error.h"
#include "cybel/metrics/metric_man.h"
#include "cybel/renderer/gl_common.h"
#include "cybel/renderer/viewport.h"

// - https://github.com/g-truc/glm/blob/master/manual.md#-12-using-separated-headers
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>

#include <utility>

namespace cybel {

std::string GlesRenderer::fetch_info_log(GLuint handle,InfoLogType type) {
  GLint len = 0;

  switch(type) {
    case InfoLogType::kShader:
      glGetShaderiv(handle,GL_INFO_LOG_LENGTH,&len);
      break;

    case InfoLogType::kProgram:
      glGetProgramiv(handle,GL_INFO_LOG_LENGTH,&len);
      break;
  }

  if(len <= 0) { return ""; }

  std::string msg(static_cast<std::size_t>(len),0);

  switch(type) {
    case InfoLogType::kShader:
      glGetShaderInfoLog(handle,len,NULL,msg.data());
      break;

    case InfoLogType::kProgram:
      glGetProgramInfoLog(handle,len,NULL,msg.data());
      break;
  }

  return msg;
}

GlesRenderer::GlesRenderer(const Size2i& size,const Size2i& target_size,const Color4f& clear_color)
  : Renderer(size,target_size,clear_color) {
  init();
}

void GlesRenderer::init() {
  init_prog();
  quad_buffer_.init();

  for(auto& quad_bag : quad_buffer_bags_) {
    quad_bag->init();
  }

  glDepthRangef(0.0f,1.0f);
  glClearDepthf(1.0f);

  const auto error = glGetError();

  if(error != GL_NO_ERROR) {
    throw CybelError{"Failed to init GLES renderer: {}.",GlCommon::fetch_error_str(error)};
  }
}

void GlesRenderer::init_prog() {
  // NOTE: For WebGL, `#version` must be on the very first line (no spaces/newlines before it).
  const Shader vert_shader{GL_VERTEX_SHADER,R"(#version 300 es
    precision highp float; // Best for positions & physics.

    uniform mat4 proj_mat;
    uniform mat4 model_mat;

    // Use layout location so don't need to call glGetAttribLocation(), glBindAttribLocation(), etc.
    layout(location = 0) in vec3 vertex_pos;
    layout(location = 1) in vec2 tex_coord;

    out vec2 frag_tex_coord;

    void main() {
        gl_Position = proj_mat * model_mat * vec4(vertex_pos,1.0);
        frag_tex_coord = tex_coord;
    }
  )"};
  const Shader frag_shader{GL_FRAGMENT_SHADER,R"(#version 300 es
    precision mediump float; // Best for colors, normals, & general math.

    in vec2 frag_tex_coord;

    uniform vec4 color;
    uniform bool use_tex;
    uniform sampler2D tex_2d;

    layout(location = 0) out vec4 out_color;

    void main() {
      if(use_tex) {
          out_color = texture(tex_2d,frag_tex_coord) * color;
      } else {
          out_color = color;
      }

      // This "could" be slightly faster by avoiding branching, but I dunno.
      //out_color = mix(color,texture(tex_2d,frag_tex_coord) * color,float(use_tex));
    }
  )"};
  GLenum error = GL_NO_ERROR;

  prog_.init(vert_shader,frag_shader);

  glUseProgram(prog_.handle());
  error = glGetError();

  if(error != GL_NO_ERROR) {
    throw CybelError{"Failed to use GLES program: {}.",GlCommon::fetch_error_str(error)};
  }

  proj_mat_loc_ = glGetUniformLocation(prog_.handle(),"proj_mat");
  model_mat_loc_ = glGetUniformLocation(prog_.handle(),"model_mat");
  color_loc_ = glGetUniformLocation(prog_.handle(),"color");
  use_tex_loc_ = glGetUniformLocation(prog_.handle(),"use_tex");
  tex_2d_loc_ = glGetUniformLocation(prog_.handle(),"tex_2d");

  // Init Vertex & Fragment shaders' vars.
  GlesRenderer::end_color();
  GlesRenderer::end_tex();

  // Init Projection & Model matrices.
  GlesRenderer::resize(view_.size);

  error = glGetError();

  if(error != GL_NO_ERROR) {
    throw CybelError{"Failed to init GLES program: {}.",GlCommon::fetch_error_str(error)};
  }
}

void GlesRenderer::on_gpu_context_loss(GpuContextKey key) {
  Renderer::on_gpu_context_loss(key);
  prog_.zombify();
  quad_buffer_.zombify();

  for(auto& quad_bag : quad_buffer_bags_) {
    quad_bag->zombify();
  }
}

void GlesRenderer::on_gpu_context_restore(GpuContextKey key) {
  Renderer::on_gpu_context_restore(key);
  init();
}

void GlesRenderer::resize(const Size2i& size) {
  Renderer::resize(size);

  const auto w = static_cast<float>(view_.size.w);
  const auto h = static_cast<float>(view_.size.h);

  ortho_proj_mat_ = glm::ortho(0.0f,w,h,0.0f,-5.0f,5.0f);
  pers_proj_mat_ = glm::perspective(glm::radians(45.0f),w / h,0.01f,5.0f);
}

Renderer& GlesRenderer::begin_2d_scene() {
  model_mat_ = kIdentityMat;

  glUniformMatrix4fv(proj_mat_loc_,1,GL_FALSE,value_ptr(ortho_proj_mat_));
  glUniformMatrix4fv(model_mat_loc_,1,GL_FALSE,value_ptr(model_mat_));

  return *this;
}

Renderer& GlesRenderer::begin_3d_scene() {
  model_mat_ = kIdentityMat;

  glUniformMatrix4fv(proj_mat_loc_,1,GL_FALSE,value_ptr(pers_proj_mat_));
  glUniformMatrix4fv(model_mat_loc_,1,GL_FALSE,value_ptr(model_mat_));

  return *this;
}

Renderer& GlesRenderer::begin_color(const Color4f& color) {
  glUniform4f(color_loc_,color.r,color.g,color.b,color.a);

  return *this;
}

Renderer& GlesRenderer::begin_tex(GLuint handle) {
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D,handle);

  glUniform1i(tex_2d_loc_,0); // GL_TEXTURE0.
  glUniform1i(use_tex_loc_,GL_TRUE);

  return *this;
}

Renderer& GlesRenderer::end_tex() {
  glUniform1i(use_tex_loc_,GL_FALSE);
  glUniform1i(tex_2d_loc_,0); // GL_TEXTURE0.

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D,0); // Unbind.

  return *this;
}

Renderer& GlesRenderer::draw_quad(const Pos3i& pos,const Size2i& size) {
  return draw_quad(kDefaultSrc,pos,size);
}

Renderer& GlesRenderer::draw_quad(const Pos4f& src,const Pos3i& pos,const Size2i& size) {
  quad_buffer_.set_vertex_data(src,build_dest_pos5f(pos,size));
  quad_buffer_.draw();

  return *this;
}

void GlesRenderer::translate_model_matrix(const Pos3f& pos) {
  model_mat_ = translate(model_mat_,glm::vec3(pos.x,pos.y,pos.z));
}

void GlesRenderer::rotate_model_matrix(float angle,const Pos3f& axis) {
  model_mat_ = rotate(model_mat_,glm::radians(angle),glm::vec3(axis.x,axis.y,axis.z));
}

void GlesRenderer::update_model_matrix() {
  glUniformMatrix4fv(model_mat_loc_,1,GL_FALSE,value_ptr(model_mat_));
}

void GlesRenderer::push_model_matrix() {
  model_mats_.push(model_mat_);
}

void GlesRenderer::pop_model_matrix() {
  if(model_mats_.empty()) { return; }

  model_mat_ = model_mats_.top();
  model_mats_.pop();

  update_model_matrix();
}

GLuint GlesRenderer::gen_quad_buffers(int count) {
  auto bag = std::make_unique<QuadBufferBag>(count);
  bag->init();

  GLuint id = 0;

  for(auto it = free_quad_buffer_ids_.begin(); it != free_quad_buffer_ids_.end();) {
    id = *it;
    it = free_quad_buffer_ids_.erase(it);

    if(id > 0 && (id - 1) < quad_buffer_bags_.size()) {
      quad_buffer_bags_[id - 1] = std::move(bag);
      return id;
    }
  }

  quad_buffer_bags_.push_back(std::move(bag));
  id = static_cast<GLuint>(quad_buffer_bags_.size());

  return id;
}

void GlesRenderer::delete_quad_buffers(GLuint id,int /*count*/) {
  if(id == 0) { return; }

  const std::size_t index = id - 1;

  if(index >= quad_buffer_bags_.size()) { return; }

  quad_buffer_bags_[index] = nullptr;
  free_quad_buffer_ids_.insert(id);
}

void GlesRenderer::compile_quad_buffer(GLuint id,int index,const QuadBufferData& data) {
  auto* buffer = quad_buffer(id,index);

  if(buffer == nullptr) { return; }

  buffer->set_data(data);
}

void GlesRenderer::draw_quad_buffer(GLuint id,int index) {
  auto* buffer = quad_buffer(id,index);

  if(buffer == nullptr) { return; }

  if(buffer->tex_handle() != 0) {
    // This is basically `wrap_tex(GLuint)` w/o the overhead.
    begin_tex(buffer->tex_handle());
    buffer->draw();

    if(curr_tex_handle_ != 0) {
      begin_tex(curr_tex_handle_);
    } else {
      end_tex();
    }
  } else {
    buffer->draw();
  }
}

GlesRenderer::QuadBufferBag* GlesRenderer::quad_buffer_bag(GLuint id) {
  if(id == 0) { return nullptr; }

  const std::size_t index = id - 1;

  if(index >= quad_buffer_bags_.size()) { return nullptr; }

  return quad_buffer_bags_[index].get();
}

GlesRenderer::QuadBuffer* GlesRenderer::quad_buffer(GLuint id,int index) {
  auto* bag = quad_buffer_bag(id);

  if(bag == nullptr) { return nullptr; }

  return bag->buffer(index);
}

GlesRenderer::Shader::Shader(GLenum type,const std::string& src)
  : handle_{glCreateShader(type)} {
  if(handle_ == 0) {
    throw CybelError{"Failed to create GLES shader [{}]: {}.",type,GlCommon::fetch_error_str()};
  }

  GLenum error = GL_NO_ERROR;

  const auto* src_cstr = reinterpret_cast<const GLchar*>(src.c_str());
  const auto len = static_cast<GLint>(src.size());

  glShaderSource(handle_,1,&src_cstr,&len);
  error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to set source of GLES shader [{}]: {}.",type,GlCommon::fetch_error_str(error)};
  }

  glCompileShader(handle_);
  error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to compile GLES shader [{}]: {}.",type,GlCommon::fetch_error_str(error)};
  }

  GLint compiled = GL_FALSE;
  glGetShaderiv(handle_,GL_COMPILE_STATUS,&compiled);

  if(compiled == GL_FALSE) {
    const auto log = fetch_info_log(handle_,InfoLogType::kShader);

    destroy();
    throw CybelError{"Failed to compile GLES shader [{}]: {}.\n> {}",type,GlCommon::fetch_error_str(),log};
  }
}

GlesRenderer::Shader::~Shader() noexcept {
  destroy();
}

void GlesRenderer::Shader::destroy() noexcept {
  if(handle_ != 0) {
    glDeleteShader(handle_);
    handle_ = 0;
  }
}

GLuint GlesRenderer::Shader::handle() const { return handle_; }

void GlesRenderer::Program::init(const Shader& vert_shader,const Shader& frag_shader) {
  handle_ = glCreateProgram();

  if(handle_ == 0) {
    throw CybelError{"Failed to create GLES program: {}.",GlCommon::fetch_error_str(glGetError())};
  }

  GLenum error = GL_NO_ERROR;

  glAttachShader(handle_,vert_shader.handle());
  glAttachShader(handle_,frag_shader.handle());
  error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to attach shaders to GLES program: {}.",GlCommon::fetch_error_str(error)};
  }

  glLinkProgram(handle_);
  error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to link GLES program: {}.",GlCommon::fetch_error_str(error)};
  }

  GLint linked = GL_FALSE;
  glGetProgramiv(handle_,GL_LINK_STATUS,&linked);

  if(linked == GL_FALSE) {
    const auto log = fetch_info_log(handle_,InfoLogType::kProgram);

    destroy();
    throw CybelError{"Failed to link GLES program: {}.\n> ",GlCommon::fetch_error_str(),log};
  }
}

GlesRenderer::Program::~Program() noexcept {
  destroy();
}

void GlesRenderer::Program::destroy() noexcept {
  if(handle_ != 0) {
    glDeleteProgram(handle_);
    handle_ = 0;
  }
}

void GlesRenderer::Program::zombify() {
  handle_ = 0;
}

GLuint GlesRenderer::Program::handle() const { return handle_; }

void GlesRenderer::QuadBuffer::init() {
  static constexpr std::size_t kRowByteCount = kVertexDataColCount * sizeof(GLfloat);
  static const auto* kTexCoordOffset = reinterpret_cast<const void*>(3 * sizeof(GLfloat));

  // VAO.
  glGenVertexArrays(1,&vao_);
  glBindVertexArray(vao_);

  // VBO.
  glGenBuffers(1,&vbo_);
  glBindBuffer(GL_ARRAY_BUFFER,vbo_);
  // - Dynamic since `vertex_data_` will be modified repeatedly and used many times.
  glBufferData(GL_ARRAY_BUFFER,kVertexDataByteCount,vertex_data_.data(),GL_DYNAMIC_DRAW);

  // EBO.
  glGenBuffers(1,&ebo_);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ebo_);
  // - Static since `kIndices` will be modified once and used many times.
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,kIndices.size() * sizeof(GLuint),kIndices.data(),GL_STATIC_DRAW);

  // Vertex pos: `layout(location = 0) in vec3 vertex_pos;`.
  glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,kRowByteCount,0);
  glEnableVertexAttribArray(0);

  // TexCoord: `layout(location = 1) in vec2 tex_coord;`.
  glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,kRowByteCount,kTexCoordOffset);
  glEnableVertexAttribArray(1);

  glBindVertexArray(0); // Unbind VAO.

  const auto error = glGetError();

  if(error != GL_NO_ERROR) {
    destroy();
    throw CybelError{"Failed to init GLES QuadBuffer: {}.",GlCommon::fetch_error_str(error)};
  }
}

GlesRenderer::QuadBuffer::QuadBuffer(QuadBuffer&& other) noexcept {
  move_from(std::move(other));
}

void GlesRenderer::QuadBuffer::move_from(QuadBuffer&& other) noexcept {
  destroy();

  tex_handle_ = std::exchange(other.tex_handle_,0);
  vao_ = std::exchange(other.vao_,0);
  vbo_ = std::exchange(other.vbo_,0);
  ebo_ = std::exchange(other.ebo_,0);
  vertex_data_ = std::move(other.vertex_data_);
}

GlesRenderer::QuadBuffer::~QuadBuffer() noexcept {
  destroy();
}

void GlesRenderer::QuadBuffer::destroy() noexcept {
  if(ebo_ != 0) {
    glDeleteBuffers(1,&ebo_);
    ebo_ = 0;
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

GlesRenderer::QuadBuffer& GlesRenderer::QuadBuffer::operator=(QuadBuffer&& other) noexcept {
  if(this != &other) { move_from(std::move(other)); }

  return *this;
}

void GlesRenderer::QuadBuffer::zombify() {
  ebo_ = 0;
  vbo_ = 0;
  vao_ = 0;
}

void GlesRenderer::QuadBuffer::draw() {
  CYBEL_METRICS_COUNT("Flush Draw",1);

  glBindVertexArray(vao_);
  glDrawElements(GL_TRIANGLES,kIndices.size(),GL_UNSIGNED_INT,0);
  glBindVertexArray(0); // Unbind VAO.
}

void GlesRenderer::QuadBuffer::set_data(const QuadBufferData& data) {
  const auto* v = data.vertices;
  const auto& src = kDefaultSrc;

  tex_handle_ = data.tex_handle;
  vertex_data_ = {
    // Vertex.             TexCoord.
    v[0].x,v[0].y,v[0].z,  src.x1,src.y1,
    v[1].x,v[1].y,v[1].z,  src.x2,src.y1,
    v[2].x,v[2].y,v[2].z,  src.x2,src.y2,
    v[3].x,v[3].y,v[3].z,  src.x1,src.y2,
  };

  update_vertex_data();
}

void GlesRenderer::QuadBuffer::set_vertex_data(const Pos4f& src,const Pos5f& pos) {
  const auto [x1,y1,x2,y2,z] = pos;

  vertex_data_ = {
    // Vertex.  TexCoord.
    x1,y1,z,    src.x1,src.y1,
    x2,y1,z,    src.x2,src.y1,
    x2,y2,z,    src.x2,src.y2,
    x1,y2,z,    src.x1,src.y2,
  };

  update_vertex_data();
}

void GlesRenderer::QuadBuffer::update_vertex_data() {
  glBindBuffer(GL_ARRAY_BUFFER,vbo_);
  glBufferSubData(GL_ARRAY_BUFFER,0,kVertexDataByteCount,vertex_data_.data());
}

GLuint GlesRenderer::QuadBuffer::tex_handle() const { return tex_handle_; }

GlesRenderer::QuadBufferBag::QuadBufferBag(int count)
  : buffers_(static_cast<std::size_t>(count)) {
  // Since no copy ctor, have to do this.
  for(std::size_t i = 0; i < buffers_.size(); ++i) {
    buffers_[i] = QuadBuffer{};
  }
}

void GlesRenderer::QuadBufferBag::init() {
  for(auto& buffer : buffers_) {
    buffer.init();
  }
}

void GlesRenderer::QuadBufferBag::zombify() {
  for(auto& buffer : buffers_) {
    buffer.zombify();
  }
}

GlesRenderer::QuadBuffer* GlesRenderer::QuadBufferBag::buffer(int index) {
  const auto i = static_cast<std::size_t>(index);

  if(i >= buffers_.size()) { return nullptr; }

  return &buffers_[i];
}

std::size_t GlesRenderer::QuadBufferBag::size() const { return buffers_.size(); }

} // namespace cybel
#endif // CYBEL_RENDERER_GLES
