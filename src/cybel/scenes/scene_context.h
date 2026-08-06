/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_SCENES_SCENE_CONTEXT_H_
#define CYBEL_SCENES_SCENE_CONTEXT_H_

#include "cybel/global.h"

#include "cybel/cybel_engine.h" // IWYU pragma: export

// IWYU pragma: begin_exports
#include "cybel/assets/asset_man.h"
#include "cybel/audio/audio_player.h"
#include "cybel/renderer/viewport.h"
#include "cybel/scenes/scene_man.h"
// IWYU pragma: end_exports

namespace cybel {

struct SceneContext final {
  CybelEngine& engine;
  SceneMan& scenes;
  AssetMan& assets;
  const Viewport& view;
  AudioPlayer& audio;
};

} // namespace cybel
#endif
