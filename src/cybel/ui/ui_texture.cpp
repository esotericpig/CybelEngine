/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "ui_texture.h"

namespace cybel {

UiTexture::UiTexture(asset_id_t id) noexcept
  : id{id} {}

void UiTexture::draw([[maybe_unused]] Renderer& ren) {
  // TODO: Implement UiTexture.
}

} // namespace cybel
