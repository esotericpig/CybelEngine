/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_GFX_FONT_ATLAS_H_
#define CYBEL_GFX_FONT_ATLAS_H_

#include "cybel/global.h"

#include "cybel/assets/asset_man_key.h"
#include "cybel/gfx/sprite_atlas.h"
#include "cybel/gfx/texture.h"
#include "cybel/math/pos.h"
#include "cybel/math/rect.h"
#include "cybel/math/size.h"

#include <cstddef>
#include <initializer_list>
#include <string_view>
#include <unordered_map>

namespace cybel {

class FontAtlas final : public SpriteAtlas {
public:
  class Config final {
  public:
    Config& offset(const Pos2i& offset);
    Config& cell_size(const Size2i& cell_size);
    Config& cell_padding(int padding);
    Config& grid_size(const Size2i& grid_size);

    Config& spacing(const Size2f& spacing);
    Config& default_rune(char32_t rune);
    Config& default_cell(const Pos2i& cell);
    Config& default_index(std::size_t index);
    Config& index_to_rune(std::string_view str);
    Config& index_to_rune(std::initializer_list<std::string_view> lines);

  private:
    friend class FontAtlas;

    SpriteAtlas::Config sprite_atlas_{};
    Size2f spacing_{};

    char32_t default_rune_ = 0;
    // Since we don't know the final grid width & height until build,
    // we have to store both the default cell & index.
    Pos2i default_cell_{};
    std::size_t default_index_ = 0;

    std::unordered_map<char32_t,std::size_t> rune_to_index_{};
  };

  explicit FontAtlas(AssetManKey,const Texture& texture,const Config& config);

  const Size2f& spacing() const;

  Rect4f rune_src_rect(char32_t rune) const;
  std::size_t rune_index(char32_t rune) const;

protected:
  Size2f spacing_{};
  std::size_t default_index_ = 0;
  std::unordered_map<char32_t,std::size_t> rune_to_index_{};
};

} // namespace cybel
#endif
