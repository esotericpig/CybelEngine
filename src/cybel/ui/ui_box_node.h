/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_UI_UI_BOX_NODE_H_
#define CYBEL_UI_UI_BOX_NODE_H_

#include "cybel/global.h"

#include "cybel/math/pos.h"
#include "cybel/math/size.h"
#include "cybel/ui/ui_node.h"

namespace cybel {

class UiBoxNode : public UiNode {
public:
  void resize(const Pos3i& pos,const Size2i& size) override;

protected:
  Pos3i pos_{};
  Size2i size_{};
};

} // namespace cybel
#endif
