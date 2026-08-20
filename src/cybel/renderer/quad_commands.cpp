/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "quad_commands.h"

#include <cstddef>
#include <utility>

namespace cybel {

void QuadCommands::clear() {
  quad_bags_.clear();
  free_quad_bag_indices_.clear();
}

GLuint QuadCommands::gen_quad_commands(int count) {
  auto quad_bag = std::make_unique<QuadCommandBag>(count);

  // First, try to find a free index.
  while(!free_quad_bag_indices_.empty()) {
    const auto index = free_quad_bag_indices_.back();
    free_quad_bag_indices_.pop_back();

    if(index < quad_bags_.size()) {
      quad_bags_[index] = std::move(quad_bag);
      const auto id = index + 1;

      return id;
    }
  }

  quad_bags_.push_back(std::move(quad_bag));
  const auto id = static_cast<GLuint>(quad_bags_.size());

  return id;
}

void QuadCommands::delete_quad_commands(GLuint id) {
  if(id < 1) { return; }

  const auto index = id - 1;
  if(index >= quad_bags_.size()) { return; }

  quad_bags_[index].reset();
  free_quad_bag_indices_.push_back(index);
}

void QuadCommands::compile_quad_command(GLuint id,int index,const QuadCommand& quad) {
  auto* quad_ptr = quad_command_mut(id,index);
  if(!quad_ptr) { return; }

  *quad_ptr = quad;
}

QuadCommand* QuadCommands::quad_command_mut(GLuint id,int index) {
  return const_cast<QuadCommand*>(std::as_const(*this).quad_command(id,index));
}

const QuadCommand* QuadCommands::quad_command(GLuint id,int index) const {
  if(id < 1 || index < 0) { return nullptr; }

  const auto quad_bag_i = id - 1;
  if(quad_bag_i >= quad_bags_.size()) { return nullptr; }

  const auto& quad_bag_ptr = quad_bags_[quad_bag_i];
  if(!quad_bag_ptr) { return nullptr; }

  const auto& quad_bag = *quad_bag_ptr;

  const auto quad_i = static_cast<std::size_t>(index);
  if(quad_i >= quad_bag.size()) { return nullptr; }

  return &quad_bag[quad_i];
}

} // namespace cybel
