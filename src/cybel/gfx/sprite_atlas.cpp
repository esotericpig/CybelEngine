/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "sprite_atlas.h"

#include <algorithm>

namespace cybel {

SpriteAtlas::SpriteAtlas(AssetManKey,const Texture& texture,const Config& config)
  : tex_handle_{texture.handle()},
    tex_size_{texture.tex_size()},
    grid_size_{std::max(config.grid_size.w,0),std::max(config.grid_size.h,0)},
    index_to_src_pos_(static_cast<std::size_t>(grid_size_.area())) {
  const auto src_rect = Texture::calc_src_rect(
    tex_size_.to_size2<int>(),
    config.offset,
    config.cell_size,
    config.cell_padding
  );

  cell_size_ = src_rect.size;

  // Don't subtract padding, for cell offset math with col & row.
  const Size2i full_cell_size{
    .w = std::max(config.cell_size.w,0),
    .h = std::max(config.cell_size.h,0),
  };

  for(std::size_t i = 0; i < index_to_src_pos_.size(); ++i) {
    const int col = static_cast<int>(i) % grid_size_.w;
    const int row = static_cast<int>(i) / grid_size_.w;

    index_to_src_pos_[i] = Pos2f{
      .x = src_rect.pos.x + static_cast<float>(full_cell_size.w * col),
      .y = src_rect.pos.y + static_cast<float>(full_cell_size.h * row),
    };
  }
}

const Size2f& SpriteAtlas::cell_size() const { return cell_size_; }

const Size2i& SpriteAtlas::grid_size() const { return grid_size_; }

std::size_t SpriteAtlas::cell_count() const { return index_to_src_pos_.size(); }

const Size2f& SpriteAtlas::tex_size() const { return tex_size_; }

Rect4f SpriteAtlas::src_rect(const Pos2i& cell) const {
  return src_rect(static_cast<std::size_t>(cell.x) + static_cast<std::size_t>(cell.y * grid_size_.w));
}

Rect4f SpriteAtlas::src_rect(std::size_t index) const {
  if(index >= index_to_src_pos_.size()) [[unlikely]] { return Rect4f{}; }

  return Rect4f{
    .pos = index_to_src_pos_[index],
    .size = cell_size_,
  };
}

GLuint SpriteAtlas::tex_handle() const { return tex_handle_; }

} // namespace cybel
