/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "sprite.h"

namespace cybel {

Sprite::Sprite(AssetManKey,const Texture& texture,const Config& config)
  : tex_handle_{texture.handle()},
    tex_size_{texture.tex_size()},
    src_rect_{Texture::calc_src_rect(
      tex_size_.to_size2<int>(),
      texture.src_rect().pos.to_pos2<int>() + config.offset,
      config.size,
      config.padding
    )} {}

const Size2f& Sprite::size() const { return src_rect_.size; }

const Size2f& Sprite::tex_size() const { return tex_size_; }

const Rect4f& Sprite::src_rect() const { return src_rect_; }

GLuint Sprite::tex_handle() const { return tex_handle_; }

} // namespace cybel
