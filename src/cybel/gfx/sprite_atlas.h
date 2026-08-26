/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_GFX_SPRITE_ATLAS_H_
#define CYBEL_GFX_SPRITE_ATLAS_H_

#include "cybel/global.h"

#include "cybel/assets/asset_man_key.h"
#include "cybel/gfx/texture.h"
#include "cybel/math/pos.h"
#include "cybel/math/rect.h"
#include "cybel/math/size.h"
#include "cybel/wraps/opengl.h"

#include <concepts>
#include <cstddef>
#include <vector>

namespace cybel {

class SpriteAtlas {
public:
  struct Config final {
    Pos2i offset{};
    Size2i cell_size{};
    int cell_padding = 0;
    Size2i grid_size{};
  };

  explicit SpriteAtlas(AssetManKey,const Texture& texture,const Config& config);
  virtual ~SpriteAtlas() noexcept = default;

  SpriteAtlas(const SpriteAtlas& other) = delete;
  SpriteAtlas& operator=(const SpriteAtlas& other) = delete;

  SpriteAtlas(SpriteAtlas&& other) noexcept = default;
  /// Prevents object slicing.
  SpriteAtlas(std::derived_from<SpriteAtlas> auto&& other) noexcept = delete;
  SpriteAtlas& operator=(SpriteAtlas&& other) noexcept = default;
  /// Prevents object slicing.
  SpriteAtlas& operator=(std::derived_from<SpriteAtlas> auto&& other) noexcept = delete;

  const Size2f& cell_size() const;
  const Size2i& grid_size() const;
  std::size_t cell_count() const;

  const Size2f& tex_size() const;
  Rect4f src_rect(const Pos2i& cell) const;
  Rect4f src_rect(std::size_t index) const;
  GLuint tex_handle() const;

protected:
  GLuint tex_handle_ = 0;
  Size2f tex_size_{};
  Size2f cell_size_{};
  Size2i grid_size_{};
  std::vector<Pos2f> index_to_src_pos_{};
};

} // namespace cybel
#endif
