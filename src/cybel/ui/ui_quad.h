/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_UI_UI_QUAD_H_
#define CYBEL_UI_UI_QUAD_H_

#include "cybel/global.h"

#include "cybel/gfx/color.h"
#include "cybel/renderer/renderer.h"
#include "cybel/ui/ui_box_node.h"

namespace cybel {

/// Mainly used for testing/debugging purposes.
class UiQuad : public UiBoxNode {
public:
  Color4f color{};

  explicit UiQuad() noexcept = default;
  explicit UiQuad(const Color4f& color) noexcept;

  void draw(Renderer& ren) override;
};

} // namespace cybel
#endif
