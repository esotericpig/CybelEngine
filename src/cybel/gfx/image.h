/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_GFX_IMAGE_H_
#define CYBEL_GFX_IMAGE_H_

#include "cybel/global.h"

#include "cybel/assets/asset_man_key.h"
#include "cybel/gfx/color.h"
#include "cybel/math/size.h"
#include "cybel/wraps/sdl.h"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>

namespace cybel {

class Image final {
public:
  class PixelsGuard final {
  public:
    ~PixelsGuard() noexcept;

    PixelsGuard(const PixelsGuard& other) = default;
    PixelsGuard& operator=(const PixelsGuard& other) = default;

    PixelsGuard(PixelsGuard&& other) noexcept = default;
    PixelsGuard& operator=(PixelsGuard&& other) noexcept = default;

    const void* pixels() const;

  private:
    friend class Image;

    std::reference_wrapper<const Image> image_;

    explicit PixelsGuard(const Image& image);
  };

  using EditPixel = std::function<void(Color4f& color)>;

  explicit Image(AssetManKey,const std::filesystem::path& file);
  explicit Image(const Size2i& size,const Color4f& color);
  ~Image() noexcept;

  Image(const Image& other) = delete;
  Image& operator=(const Image& other) = delete;

  Image(Image&& other) noexcept;
  Image& operator=(Image&& other) noexcept;

  Image dup(bool make_editable = true) const;
  Image& make_power_of_2();

  Image& make_weird();
  Image& colorize(const Color4f& to_color);
  Image& edit_pixels(const EditPixel& edit_pixel);

  const std::string& id() const;
  const Size2i& size() const;
  std::uint8_t bytes_per_pixel() const;
  bool is_red_first() const;

  const Size2i& full_size() const;
  [[nodiscard]] PixelsGuard lock_pixels() const;
  SDL_Surface* handle() const;

private:
  std::string id_{};
  SDL_Surface* handle_ = nullptr;
  Size2i full_size_{};
  Size2i size_{};
  mutable bool is_locked_ = false;

  explicit Image() noexcept = default;

  void destroy() noexcept;
  void move_from(Image&& other) noexcept;

  void lock() const;
  void unlock() const noexcept;

  const void* pixels() const;
};

} // namespace cybel
#endif
