/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_SCENES_SCENE_MAN_H_
#define CYBEL_SCENES_SCENE_MAN_H_

#include "cybel/global.h"

#include "cybel/scenes/scene_bag.h"
#include "cybel/scenes/scene_types.h"

#include <functional>
#include <memory>
#include <vector>

namespace cybel {

class Scene;

/// Only one scene action can occur per frame and first one wins.
class SceneMan final {
public:
  using BuildScene = std::function<SceneBag(scene_id_t id)>;
  using OnSceneChange = std::function<void(Scene&)>;

  explicit SceneMan(BuildScene build_scene,OnSceneChange on_scene_enter,OnSceneChange on_scene_exit);

  template <SceneIdLike Id>
  bool push_scene(Id id_like);
  bool pop_scene();
  bool pop_all_scenes();
  bool restart_scene();

  Scene& curr_scene() const;
  scene_id_t curr_scene_id() const;
  bool has_prev_scenes() const;
  const std::vector<SceneBag>& prev_scene_bags() const;

private:
  friend class CybelEngine;

  enum class Action {
    kNone,
    kPushScene,
    kPopScene,
    kPopAllScenes,
    kRestartScene,
  };

  static SceneBag make_empty_scene_bag();
  static inline const SceneBag kEmptySceneBag = make_empty_scene_bag();

  BuildScene build_scene_{};
  OnSceneChange on_scene_enter_{};
  OnSceneChange on_scene_exit_{};

  SceneBag curr_scene_bag_ = kEmptySceneBag;
  std::vector<SceneBag> prev_scene_bags_{};

  Action pending_action_ = Action::kNone;
  SceneBag pending_scene_bag_{};

  void commit_pending();
  void commit_push_scene();
  void commit_pop_scene();
  void commit_pop_all_scenes();
  void commit_restart_scene();
  void cancel_pending();

  void set_curr_scene(SceneBag new_scene_bag);
};

template <SceneIdLike Id>
bool SceneMan::push_scene(Id id_like) {
  const auto id = static_cast<scene_id_t>(id_like);

  if(pending_action_ != Action::kNone) {
    return pending_action_ == Action::kPushScene && pending_scene_bag_.id == id;
  }

  pending_scene_bag_ = build_scene_(id);

  if(!pending_scene_bag_.scene || pending_scene_bag_ == kEmptySceneBag) {
    return false;
  }

  pending_action_ = Action::kPushScene;
  return true;
}

} // namespace cybel
#endif
