/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "texture.h"

#include "cybel/core/cybel_error.h"
#include "cybel/renderer/gl_common.h"
#include "cybel/wraps/sdl.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace cybel {

Rect4f Texture::calc_src_rect(const Size2i& tex_size,const Pos2i& offset,const Size2i& size,int padding) {
  const int p2 = padding * 2;

  return Rect4f{
    .pos = Pos2f{
      .x = static_cast<float>(offset.x + padding),
      .y = static_cast<float>(offset.y + padding),
    },
    .size = Size2f{
      .w = calc_src_size_dim(tex_size.w,offset.x,size.w,p2),
      .h = calc_src_size_dim(tex_size.h,offset.y,size.h,p2),
    },
  };
}

float Texture::calc_src_size_dim(int tex_dim,int offset,int dim,int padding2) {
  if(dim == 0) {
    dim = tex_dim - offset;
  } else if(dim < 0) {
    dim = tex_dim - offset + dim; // Subtract by `dim`.
  }
  // Else if dim > 0, use dim as-is (no -offset).

  return static_cast<float>(std::max(dim - padding2,1));
}

Texture::Texture(AssetManKey,const Image& image,const Config& config) {
  const Size2i full_size{std::max(image.full_size().w,0),std::max(image.full_size().h,0)};
  const Size2i src_size{std::max(image.size().w,0),std::max(image.size().h,0)};

  // Must be 1+ to prevent divides by 0.
  tex_size_.set(static_cast<float>(std::max(full_size.w,1)),static_cast<float>(std::max(full_size.h,1)));
  src_rect_ = calc_src_rect(src_size,config.offset,config.size,config.padding);

  GlCommon::clear_errors();
  GLenum error = GL_NO_ERROR;

  const auto bypp = image.bytes_per_pixel();
  GLint image_align = 4; // Valid values: 1, 2, 4 (default), 8.
  GLenum image_fmt = GL_RGBA;
  constexpr GLenum image_type = GL_UNSIGNED_BYTE;

  switch(bypp) {
    case 4:
      image_align = 4;
      image_fmt = image.is_red_first() ? GL_RGBA : GL_BGRA;
      break;

    case 3:
      image_align = 1;
      image_fmt = image.is_red_first() ? GL_RGB : GL_BGR;
      break;

    default:
      throw CybelError{"Unsupported Bytes Per Pixel `{}` for Image `{}`.",bypp,image.id()};
  }

  glGenTextures(1,&handle_);
  glBindTexture(GL_TEXTURE_2D,handle_);

  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);

  if(config.mipmaps) {
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);

    if(!GLEW_VERSION_3_0) { // Legacy OpenGL v2.1.
      glTexParameteri(GL_TEXTURE_2D,GL_GENERATE_MIPMAP,GL_TRUE);
    }
  } else {
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);

    // - https://wikis.khronos.org/opengl/Common_Mistakes#Creating_a_complete_texture
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_BASE_LEVEL,0);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAX_LEVEL,0);
  }

  {
    const auto pg = image.lock_pixels();

    // I didn't have any problems without this, but could be needed.
    // - https://wikis.khronos.org/opengl/Common_Mistakes#Texture_upload_and_pixel_reads
    glPixelStorei(GL_UNPACK_ALIGNMENT,image_align);

    // - https://wikis.khronos.org/opengl/Common_Mistakes#Image_precision
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,full_size.w,full_size.h,0,image_fmt,image_type,pg.pixels());

    glPixelStorei(GL_UNPACK_ALIGNMENT,4); // Reset to default.
  }

  if(config.mipmaps && GLEW_VERSION_3_0) {
    glGenerateMipmap(GL_TEXTURE_2D);
  }

  glBindTexture(GL_TEXTURE_2D,0); // Unbind texture.

  error = glGetError();

  if(error != GL_NO_ERROR) {
    // Just eat the errors, so a blank texture is shown instead of crashing.
    std::cerr << "[WARN] Failed to gen/bind Texture for Image `" << image.id()
              << "`: " << GlCommon::fetch_error_str(error) << '.' << std::endl;
    GlCommon::clear_errors();
  }
}

Texture::Texture(AssetManKey key,const Color4f& color)
  : Texture{key,Size2i{2,2},color} {}

Texture::Texture(AssetManKey,Size2i size,const Color4f& color) {
  size.set(std::max(size.w,1),std::max(size.h,1));

  tex_size_.set(static_cast<float>(size.w),static_cast<float>(size.h));
  src_rect_.size = tex_size_;

  GlCommon::clear_errors();
  GLenum error = GL_NO_ERROR;

  constexpr std::uint8_t bypp = 4;
  const auto pixel_count = static_cast<std::size_t>(size.area()) * bypp;
  const auto pixels = std::make_unique_for_overwrite<SDL_Color[]>(pixel_count);
  const SDL_Color sdl_color{
    .r = color.byte_r(),
    .g = color.byte_g(),
    .b = color.byte_b(),
    .a = color.byte_a(),
  };

  std::fill_n(pixels.get(),pixel_count,sdl_color);

  glGenTextures(1,&handle_);
  glBindTexture(GL_TEXTURE_2D,handle_);

  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_BASE_LEVEL,0);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAX_LEVEL,0);

  glPixelStorei(GL_UNPACK_ALIGNMENT,4);
  glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,size.w,size.h,0,GL_RGBA,GL_UNSIGNED_BYTE,pixels.get());

  glBindTexture(GL_TEXTURE_2D,0); // Unbind texture.

  error = glGetError();

  if(error != GL_NO_ERROR) {
    // Just eat the errors, so a blank texture is shown instead of crashing.
    std::cerr << "[WARN] Failed to gen/bind Texture for Color " << color.to_byte_str()
              << ": " << GlCommon::fetch_error_str(error) << '.' << std::endl;
    GlCommon::clear_errors();
  }
}

Texture::~Texture() noexcept {
  destroy();
}

void Texture::destroy() noexcept {
  if(handle_ != 0) {
    glDeleteTextures(1,&handle_);
    handle_ = 0;
  }
}

Texture::Texture(Texture&& other) noexcept {
  move_from(std::move(other));
}

Texture& Texture::operator=(Texture&& other) noexcept {
  if(this != &other) {
    destroy();
    move_from(std::move(other));
  }

  return *this;
}

void Texture::move_from(Texture&& other) noexcept {
  tex_size_ = std::exchange(other.tex_size_,Size2f{1.0f,1.0f}); // Ensure 1+.
  src_rect_ = std::exchange(other.src_rect_,Rect4f{});
  handle_ = std::exchange(other.handle_,0);
}

void Texture::zombify(AssetManKey) noexcept {
  handle_ = 0;
}

const Size2f& Texture::size() const { return src_rect_.size; }

const Size2f& Texture::tex_size() const { return tex_size_; }

const Rect4f& Texture::src_rect() const { return src_rect_; }

GLuint Texture::handle() const { return handle_; }

} // namespace cybel
