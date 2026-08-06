/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_ASSETS_ASSET_MAN_KEY_H_
#define CYBEL_ASSETS_ASSET_MAN_KEY_H_

#include "cybel/global.h"

namespace cybel {

/// Only AssetMan can create/zombify assets.
class AssetManKey final {
private:
  friend class AssetMan;

  explicit constexpr AssetManKey() noexcept = default;
};

} // namespace cybel
#endif
