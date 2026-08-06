/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_ASSETS_ASSET_TYPES_H_
#define CYBEL_ASSETS_ASSET_TYPES_H_

#include "cybel/global.h"

#include "cybel/core/id_concepts.h"

#include <cstddef>

namespace cybel {

using asset_id_t = std::size_t;

template <typename T>
concept AssetIdLike = IdLike<T,asset_id_t>;

} // namespace cybel
#endif
