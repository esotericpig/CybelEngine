/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_UI_UI_TEXTURE_H_
#define CYBEL_UI_UI_TEXTURE_H_

#include "cybel/global.h"

#include "cybel/assets/asset_types.h"
#include "cybel/renderer/renderer.h"
#include "cybel/ui/ui_box_node.h"

namespace cybel {

class UiTexture : public UiBoxNode {
public:
  asset_id_t id{};

  explicit UiTexture(asset_id_t id) noexcept;

  void draw(Renderer& ren) override;
};

} // namespace cybel
#endif
