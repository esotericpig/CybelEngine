/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_DRAW_PARAMS_H_
#define CYBEL_RENDERER_DRAW_PARAMS_H_

#include "cybel/global.h"

#include "cybel/assets/asset_types.h"
#include "cybel/gfx/color.h"
#include "cybel/math/pos.h"
#include "cybel/math/rect.h"
#include "cybel/math/size.h"

namespace cybel {

namespace DrawParams {
  inline constexpr Size2f kDefaultRotationPivot{0.5f,0.5f};
  inline constexpr Pos3f kDefaultRotationAxis{0.0f,0.0f,1.0f};

  inline constexpr float kDefaultFontSize = 33.0f;
}

struct DrawQuadParams final {
  Size2f size{};
  float scale = 1.0f;
  Size2f scales = SizeConsts::kUnscaled2f;
  Color4f color = ColorConsts::kUnset;

  float rot_angle = 0.0f; /// In degrees.
  Size2f rot_pivot = DrawParams::kDefaultRotationPivot; /// Ratio of size in range [0.0,1.0].
  Pos3f rot_offset = PosConsts::kUnset3f; /// Pivot pos by offset, instead of by `rot_pivot` ratio.
  Pos3f rot_axis = DrawParams::kDefaultRotationAxis;
};

struct DrawTextureParams final {
  Size2f size = SizeConsts::kUnset2f;
  float scale = 1.0f;
  Size2f scales = SizeConsts::kUnscaled2f;
  bool flip_w = false;
  bool flip_h = false;
  Color4f tint = ColorConsts::kUnset;

  float rot_angle = 0.0f; /// In degrees.
  Size2f rot_pivot = DrawParams::kDefaultRotationPivot; /// Ratio of size in range [0.0,1.0].
  Pos3f rot_offset = PosConsts::kUnset3f; /// Pivot pos by offset, instead of by `rot_pivot` ratio.
  Pos3f rot_axis = DrawParams::kDefaultRotationAxis;

  float src_scale = 1.0f;
  Size2f src_scales = SizeConsts::kUnscaled2f;
  Rect4f src_rect = RectConsts::kUnset4f;
};

struct FontAtlasStyle final {
  asset_id_t id{};
  Size2f rune_size = SizeConsts::kUnset2f;

  float font_size = -1.0f;
  Size2f font_spacing = SizeConsts::kUnset2f;
  Color4f font_color = ColorConsts::kUnset;
  Color4f bg_color = ColorConsts::kUnset;
};

struct DrawTextParams final {
  float font_size = -1.0f;
  Size2f font_spacing = SizeConsts::kUnset2f;
  Color4f font_color = ColorConsts::kUnset;
  Color4f bg_color = ColorConsts::kUnset;

  Size2f rune_size = SizeConsts::kUnset2f;
  float rune_scale = 1.0f;
  Size2f rune_scales = SizeConsts::kUnscaled2f;

  float rot_angle = 0.0f; /// In degrees.
  Size2f rot_pivot = DrawParams::kDefaultRotationPivot; /// Ratio of size in range [0.0,1.0].
  Pos3f rot_offset = PosConsts::kUnset3f; /// Pivot pos by offset, instead of by `rot_pivot` ratio.
  Pos3f rot_axis = DrawParams::kDefaultRotationAxis;
};

} // namespace cybel
#endif
