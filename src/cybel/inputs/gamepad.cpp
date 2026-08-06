/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "gamepad.h"

#include <iostream>
#include <utility>

namespace cybel {

Gamepad::~Gamepad() noexcept {
  close();
}

Gamepad::Gamepad(Gamepad&& other) noexcept {
  move_from(std::move(other));
}

Gamepad& Gamepad::operator=(Gamepad&& other) noexcept {
  if(this != &other) {
    close();
    move_from(std::move(other));
  }

  return *this;
}

void Gamepad::move_from(Gamepad&& other) noexcept {
  id_ = std::exchange(other.id_,-1);
  handle_ = std::exchange(other.handle_,nullptr);
}

void Gamepad::open(int id) noexcept {
  close();

  handle_ = SDL_GameControllerOpen(id);

  if(!handle_) {
    std::cerr << "[WARN] Failed to open Gamepad `" << id << "`: " << SDL_GetError() << '.'
              << std::endl;
    return;
  }

  id_ = id;
}

void Gamepad::close() noexcept {
  if(handle_) {
    SDL_GameControllerClose(handle_);
    handle_ = nullptr;

    id_ = -1;
  }
}

Gamepad::operator bool() const { return handle_ != nullptr; }

bool Gamepad::matches(int id) const {
  return handle_ && id_ == id;
}

int Gamepad::id() const { return id_; }

SDL_GameController* Gamepad::handle() const { return handle_; }

} // namespace cybel
