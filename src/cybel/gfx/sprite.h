/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_GFX_SPRITE_H_
#define CYBEL_GFX_SPRITE_H_

#include "cybel/global.h"

#include "cybel/assets/asset_man_key.h"
#include "cybel/gfx/texture.h"
#include "cybel/math/pos.h"
#include "cybel/math/rect.h"
#include "cybel/math/size.h"
#include "cybel/wraps/opengl.h"

namespace cybel {

class Sprite final {
public:
  struct Config final {
    Pos2i offset{};
    Size2i size{};
    int padding = 0;
  };

  explicit Sprite(AssetManKey,const Texture& texture,const Config& config);

  const Size2f& size() const;

  const Size2f& tex_size() const;
  const Rect4f& src_rect() const;
  GLuint tex_handle() const;

private:
  GLuint tex_handle_ = 0;
  Size2f tex_size_{};
  Rect4f src_rect_{};
};

} // namespace cybel
#endif
