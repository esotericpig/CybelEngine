/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "font_atlas.h"

#include "cybel/text/rune_view.h"

#include <utility>

namespace cybel {

FontAtlas::FontAtlas(AssetManKey key,const Texture& texture,const Config& config)
  : SpriteAtlas{key,texture,config.sprite_atlas_},
    spacing_{config.spacing_},
    rune_to_index_{config.rune_to_index_} {
  if(config.default_rune_ != 0) {
    for(auto [rune,index] : rune_to_index_) {
      if(rune == config.default_rune_) {
        default_index_ = index;
        break;
      }
    }
  } else if((config.default_cell_.x > 0 || config.default_cell_.y > 0) &&
            (config.default_cell_.x < grid_size_.w && config.default_cell_.y < grid_size_.h)) {
    default_index_ = static_cast<std::size_t>(config.default_cell_.x) +
                     static_cast<std::size_t>(config.default_cell_.y * grid_size_.w);
  } else if(config.default_index_ > 0) {
    default_index_ = config.default_index_;
  }

  if(default_index_ >= rune_to_index_.size()) {
    default_index_ = rune_to_index_.empty() ? 0 : (rune_to_index_.size() - 1);
  }
}

const Size2f& FontAtlas::spacing() const { return spacing_; }

Rect4f FontAtlas::rune_src_rect(char32_t rune) const {
  return src_rect(rune_index(rune));
}

std::size_t FontAtlas::rune_index(char32_t rune) const {
  const auto it = rune_to_index_.find(rune);
  if(it == rune_to_index_.end()) [[unlikely]] { return default_index_; }

  return it->second;
}

FontAtlas::Config& FontAtlas::Config::offset(const Pos2i& offset) {
  sprite_atlas_.offset = offset;

  return *this;
}

FontAtlas::Config& FontAtlas::Config::cell_size(const Size2i& cell_size) {
  sprite_atlas_.cell_size = cell_size;

  return *this;
}

FontAtlas::Config& FontAtlas::Config::cell_padding(int padding) {
  sprite_atlas_.cell_padding = padding;

  return *this;
}

FontAtlas::Config& FontAtlas::Config::grid_size(const Size2i& grid_size) {
  sprite_atlas_.grid_size = grid_size;

  return *this;
}

FontAtlas::Config& FontAtlas::Config::spacing(const Size2f& spacing) {
  spacing_ = spacing;

  return *this;
}

FontAtlas::Config& FontAtlas::Config::default_rune(char32_t rune) {
  default_rune_ = rune;
  default_cell_.set(0,0);
  default_index_ = 0;

  return *this;
}

FontAtlas::Config& FontAtlas::Config::default_cell(const Pos2i& cell) {
  default_rune_ = 0;
  default_cell_ = cell;
  default_index_ = 0;

  return *this;
}

FontAtlas::Config& FontAtlas::Config::default_index(std::size_t index) {
  default_rune_ = 0;
  default_cell_.set(0,0);
  default_index_ = index;

  return *this;
}

FontAtlas::Config& FontAtlas::Config::index_to_rune(std::string_view str) {
  rune_to_index_.clear();

  Size2i grid_size{.w = 0,.h = 0};
  int rune_count = 0;

  for(std::size_t index = 0; const auto& r : RuneView{str}) {
    if(r.rune == '\n') {
      if(rune_count > grid_size.w) {
        grid_size.w = rune_count;
      }
      rune_count = 0;
    } else {
      rune_to_index_[r.rune] = index++;
      ++rune_count;
    }
  }

  if(rune_count > grid_size.w) {
    grid_size.w = rune_count;
  }

  return this->grid_size(grid_size);
}

FontAtlas::Config& FontAtlas::Config::index_to_rune(std::initializer_list<std::string_view> lines) {
  rune_to_index_.clear();

  Size2i grid_size{
    .w = 0,
    .h = static_cast<int>(lines.size()),
  };

  for(std::size_t index = 0; const auto& line : lines) {
    int rune_count = 0;

    for(const auto& r : RuneView{line}) {
      rune_to_index_[r.rune] = index++;
      ++rune_count;
    }

    if(rune_count > grid_size.w) {
      grid_size.w = rune_count;
    }
  }

  return this->grid_size(grid_size);
}

} // namespace cybel
