/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_GFX_TEXTURE_H_
#define CYBEL_GFX_TEXTURE_H_

#include "cybel/global.h"

#include "cybel/assets/asset_man_key.h"
#include "cybel/gfx/color.h"
#include "cybel/gfx/image.h"
#include "cybel/math/pos.h"
#include "cybel/math/rect.h"
#include "cybel/math/size.h"
#include "cybel/wraps/opengl.h"

namespace cybel {

class Texture final {
public:
  struct Config final {
    Pos2i offset{};
    Size2i size{};
    int padding = 0;

    bool mipmaps = false;
  };

  static Rect4f calc_src_rect(const Size2i& tex_size,const Pos2i& offset,const Size2i& size,int padding);

  /// Only supports images with pixel formats: RGB, RGBA, BGR, or BGRA.
  explicit Texture(AssetManKey,const Image& image,const Config& config);
  explicit Texture(AssetManKey,const Color4f& color);
  explicit Texture(AssetManKey,Size2i size,const Color4f& color);
  ~Texture() noexcept;

  Texture(const Texture& other) = delete;
  Texture& operator=(const Texture& other) = delete;

  Texture(Texture&& other) noexcept;
  Texture& operator=(Texture&& other) noexcept;

  void zombify(AssetManKey) noexcept;

  const Size2f& size() const;

  const Size2f& tex_size() const;
  const Rect4f& src_rect() const;
  GLuint handle() const;

private:
  Size2f tex_size_{};
  Rect4f src_rect_{};
  GLuint handle_ = 0;

  static float calc_src_size_dim(int tex_dim,int offset,int dim,int padding2);

  void destroy() noexcept;
  void move_from(Texture&& other) noexcept;
};

} // namespace cybel
#endif
