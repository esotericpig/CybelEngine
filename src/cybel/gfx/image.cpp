/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "image.h"

#include "cybel/core/cybel_error.h"

#include <algorithm>
#include <bit>
#include <cstddef>
#include <iostream>
#include <utility>

namespace cybel {

Image::Image(AssetManKey,const std::filesystem::path& file)
  : id_{file} {
  const auto file_str = file.u8string();
  const auto* file_cstr = reinterpret_cast<const char*>(file_str.c_str());

  handle_ = IMG_Load(file_cstr);

  if(!handle_) {
    throw CybelError{"Failed to load Image file `{}`: {}.",file_cstr,IMG_GetError()};
  }

  full_size_ = Size2i{std::max(handle_->w,0),std::max(handle_->h,0)};
  size_ = full_size_;
}

Image::Image(const Size2i& size,const Color4f& color)
  : id_{"Color4f://" + color.to_byte_str()},
    full_size_{std::max(size.w,0),std::max(size.h,0)},
    size_{full_size_} {
  handle_ = SDL_CreateRGBSurfaceWithFormat(0,full_size_.w,full_size_.h,32,SDL_PIXELFORMAT_RGBA32);

  if(!handle_) {
    throw CybelError{"Failed to create Image from `{}`: {}.",id_,SDL_GetError()};
  }

  const auto pixel = SDL_MapRGBA(handle_->format,color.byte_r(),color.byte_g(),color.byte_b(),color.byte_a());

  SDL_FillRect(handle_,nullptr,pixel); // Null rect to fill entire surface.
}

Image::~Image() noexcept {
  destroy();
}

void Image::destroy() noexcept {
  if(handle_) {
    unlock();
    SDL_FreeSurface(handle_);
    handle_ = nullptr;
  }
}

Image::Image(Image&& other) noexcept {
  move_from(std::move(other));
}

Image& Image::operator=(Image&& other) noexcept {
  if(this != &other) {
    destroy();
    move_from(std::move(other));
  }

  return *this;
}

void Image::move_from(Image&& other) noexcept {
  id_ = std::exchange(other.id_,"");
  handle_ = std::exchange(other.handle_,nullptr);
  full_size_ = std::exchange(other.full_size_,Size2i{});
  size_ = std::exchange(other.size_,Size2i{});
  is_locked_ = std::exchange(other.is_locked_,false);
}

Image Image::dup(bool make_editable) const {
  Image image{};

  image.id_ = id_;
  image.full_size_ = full_size_;
  image.size_ = size_;

  if(make_editable && SDL_PIXELTYPE(handle_->format->format) != SDL_PIXELTYPE_PACKED32) {
    image.handle_ = SDL_ConvertSurfaceFormat(handle_,SDL_PIXELFORMAT_RGBA32,0);
  } else {
    image.handle_ = SDL_DuplicateSurface(handle_);
  }

  if(!image.handle_) {
    throw CybelError{"Failed to duplicate Image `{}`: {}.",id_,SDL_GetError()};
  }

  return image;
}

Image& Image::make_power_of_2() {
  Image image{};

  image.full_size_ = Size2i{
    .w = static_cast<int>(std::bit_ceil(static_cast<unsigned>(std::max(full_size_.w,0)))),
    .h = static_cast<int>(std::bit_ceil(static_cast<unsigned>(std::max(full_size_.h,0)))),
  };

  // Already a power of 2?
  if(full_size_ == image.full_size_) { return *this; }

  image.id_ = id_;
  image.handle_ = SDL_CreateRGBSurfaceWithFormat(0,image.full_size_.w,image.full_size_.h,32,
                                                 SDL_PIXELFORMAT_RGBA32);
  image.size_ = size_;

  if(!image.handle_) {
    throw CybelError{"Failed to create Image `{}` as power of 2 `{}x{}`: {}.",
                     id_,image.full_size_.w,image.full_size_.h,SDL_GetError()};
  }

  // Nothing to blit?
  if(full_size_.w <= 0 || full_size_.h <= 0) {
    *this = std::move(image);
    return *this;
  }

  SDL_BlendMode prev_blend_mode{};

  SDL_GetSurfaceBlendMode(handle_,&prev_blend_mode);
  SDL_SetSurfaceBlendMode(handle_,SDL_BLENDMODE_NONE);

  // Blit original image to top-left corner.
  if(SDL_BlitSurface(handle_,nullptr,image.handle_,nullptr) != 0) {
    SDL_SetSurfaceBlendMode(handle_,prev_blend_mode);

    throw CybelError{"Failed to blit Image `{}` as power of 2 `{}x{}`: {}.",
                     id_,image.full_size_.w,image.full_size_.h,SDL_GetError()};
  }

  // Pad right side.
  if(image.full_size_.w > size_.w) {
    const SDL_Rect right_edge{size_.w - 1,0,1,size_.h};
    SDL_Rect right_pad{size_.w,0,image.full_size_.w - size_.w,size_.h};

    SDL_BlitScaled(handle_,&right_edge,image.handle_,&right_pad);
  }

  // Pad bottom side.
  if(image.full_size_.h > size_.h) {
    const SDL_Rect bottom_edge{0,size_.h - 1,size_.w,1};
    SDL_Rect bottom_pad{0,size_.h,size_.w,image.full_size_.h - size_.h};

    SDL_BlitScaled(handle_,&bottom_edge,image.handle_,&bottom_pad);
  }

  // Pad bottom-right corner.
  if(image.full_size_.w > size_.w && image.full_size_.h > size_.h) {
    const SDL_Rect corner{size_.w - 1,size_.h - 1,1,1};
    SDL_Rect corner_pad{size_.w,size_.h,image.full_size_.w - size_.w,image.full_size_.h - size_.h};

    SDL_BlitScaled(handle_,&corner,image.handle_,&corner_pad);
  }

  SDL_SetSurfaceBlendMode(handle_,prev_blend_mode);
  *this = std::move(image);

  return *this;
}

Image& Image::make_weird() {
  edit_pixels([](Color4f& c) {
    std::swap(c.r,c.b);
  });

  return *this;
}

Image& Image::colorize(const Color4f& to_color) {
  // NOTE: Don't change the alpha values of the image.
  edit_pixels([&](Color4f& c) {
    c.r = std::clamp(c.r * (to_color.r / 0.5f),0.0f,1.0f);
    c.g = std::clamp(c.g * (to_color.g / 0.5f),0.0f,1.0f);
    c.b = std::clamp(c.b * (to_color.b / 0.5f),0.0f,1.0f);
  });

  return *this;
}

Image& Image::edit_pixels(const EditPixel& edit_pixel) {
  if(SDL_PIXELTYPE(handle_->format->format) != SDL_PIXELTYPE_PACKED32) {
    // Convert to a surface we can work with.
    try {
      *this = dup(true);
    } catch(const CybelError& e) {
      std::cerr << "[WARN] Failed to edit pixels: " << e.what() << std::endl;
      return *this;
    }
  }

  try {
    lock();
  } catch(const CybelError& e) {
    std::cerr << "[WARN] Failed to edit pixels: " << e.what() << std::endl;
    return *this;
  }

  const std::size_t stride = static_cast<std::size_t>(handle_->pitch) / sizeof(Uint32);
  auto* pixels = static_cast<Uint32*>(handle_->pixels);

  for(std::size_t y = 0; y < static_cast<std::size_t>(size_.h); ++y) {
    auto* row = pixels + (y * stride);

    for(std::size_t x = 0; x < static_cast<std::size_t>(size_.w); ++x) {
      Uint8 r{},g{},b{},a{};
      SDL_GetRGBA(row[x],handle_->format,&r,&g,&b,&a);

      auto color = Color4f::bytes(r,g,b,a);
      edit_pixel(color);

      row[x] = SDL_MapRGBA(handle_->format,color.byte_r(),color.byte_g(),color.byte_b(),color.byte_a());
    }
  }

  unlock();

  return *this;
}

void Image::lock() const {
  if(is_locked_ || !SDL_MUSTLOCK(handle_)) { return; }

  if(SDL_LockSurface(handle_) != 0) {
    throw CybelError{"Failed to lock Image `{}`: {}.",id_,SDL_GetError()};
  }

  is_locked_ = true;
}

void Image::unlock() const noexcept {
  if(is_locked_) {
    SDL_UnlockSurface(handle_);
    is_locked_ = false;
  }
}

const std::string& Image::id() const { return id_; }

const Size2i& Image::size() const { return size_; }

std::uint8_t Image::bytes_per_pixel() const { return handle_->format->BytesPerPixel; }

bool Image::is_red_first() const { return handle_->format->Rmask == 0x000000ff; }

const Size2i& Image::full_size() const { return full_size_; }

Image::PixelsGuard Image::lock_pixels() const { return PixelsGuard{*this}; }

const void* Image::pixels() const { return handle_->pixels; }

SDL_Surface* Image::handle() const { return handle_; }

Image::PixelsGuard::PixelsGuard(const Image& image)
  : image_{image} {
  image_.get().lock();
}

Image::PixelsGuard::~PixelsGuard() noexcept {
  image_.get().unlock();
}

const void* Image::PixelsGuard::pixels() const { return image_.get().pixels(); }

} // namespace cybel
