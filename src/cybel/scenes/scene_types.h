/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_SCENES_SCENE_TYPES_H_
#define CYBEL_SCENES_SCENE_TYPES_H_

#include "cybel/global.h"

#include "cybel/core/id_concepts.h"

#include <cstddef>

namespace cybel {

using scene_id_t = std::size_t;

template <typename T>
concept SceneIdLike = IdLike<T,scene_id_t>;

} // namespace cybel
#endif
