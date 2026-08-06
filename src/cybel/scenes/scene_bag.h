/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_SCENES_SCENE_BAG_H_
#define CYBEL_SCENES_SCENE_BAG_H_

#include "cybel/global.h"

#include "cybel/scenes/scene_types.h"

#include <memory>

namespace cybel {

class Scene;

class SceneBag final {
public:
  scene_id_t id{};
  std::shared_ptr<Scene> scene{};
  bool persist = false;

  auto operator<=>(const SceneBag& other) const = default;
  explicit operator bool() const;
  Scene* operator->() const;
  Scene& operator*() const;
};

} // namespace cybel
#endif
