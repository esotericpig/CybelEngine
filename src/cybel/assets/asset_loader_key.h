/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_ASSETS_ASSET_LOADER_KEY_H_
#define CYBEL_ASSETS_ASSET_LOADER_KEY_H_

#include "cybel/global.h"

namespace cybel {

/// Only the Asset Loaders can call the load functions in AssetMan.
class AssetLoaderKey final {
private:
  friend class CpuGfxLoader;
  friend class GpuGfxLoader;
  friend class AudioLoader;

  explicit constexpr AssetLoaderKey() noexcept = default;
};

} // namespace cybel
#endif
