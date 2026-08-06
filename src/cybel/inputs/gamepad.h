/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_INPUTS_GAMEPAD_H_
#define CYBEL_INPUTS_GAMEPAD_H_

#include "cybel/global.h"

#include "cybel/wraps/sdl.h"

namespace cybel {

class Gamepad final {
public:
  explicit Gamepad() noexcept = default;
  ~Gamepad() noexcept;

  Gamepad(const Gamepad& other) = delete;
  Gamepad& operator=(const Gamepad& other) = delete;

  Gamepad(Gamepad&& other) noexcept;
  Gamepad& operator=(Gamepad&& other) noexcept;

  void open(int id) noexcept;
  void close() noexcept;

  explicit operator bool() const;
  bool matches(int id) const;
  int id() const;

  SDL_GameController* handle() const;

private:
  int id_ = -1;
  SDL_GameController* handle_ = nullptr;

  void move_from(Gamepad&& other) noexcept;
};

} // namespace cybel
#endif
