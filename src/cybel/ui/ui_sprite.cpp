/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "ui_sprite.h"

namespace cybel {

UiSprite::UiSprite(asset_id_t id) noexcept
  : id{id} {}

void UiSprite::draw([[maybe_unused]] Renderer& ren) {
  // TODO: Implement UiSprite.
}

} // namespace cybel
