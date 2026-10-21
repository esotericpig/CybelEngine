/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_CMDS_QUAD_COMMANDS_H_
#define CYBEL_RENDERER_CMDS_QUAD_COMMANDS_H_

#include "cybel/global.h"

#include "cybel/renderer/cmds/quad_command.h"
#include "cybel/wraps/opengl.h"

#include <memory>
#include <vector>

namespace cybel {

class QuadCommands final {
public:
  void clear();

  GLuint gen_quad_commands(int count);
  void delete_quad_commands(GLuint id);
  void compile_quad_command(GLuint id,int index,const QuadCommand& quad);

  const QuadCommand* quad_command(GLuint id,int index) const;

private:
  using QuadCommandBag = std::vector<QuadCommand>;

  std::vector<std::unique_ptr<QuadCommandBag>> quad_bags_{};
  std::vector<GLuint> free_quad_bag_indices_{};

  QuadCommand* quad_command_mut(GLuint id,int index);
};

} // namespace cybel
#endif
