/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_CHRONO_FRAME_DELTA_H_
#define CYBEL_CHRONO_FRAME_DELTA_H_

#include "cybel/global.h"

#include "cybel/chrono/duration.h"

namespace cybel {

struct FrameDelta final {
  float time{};
  double time_high{};
  Duration duration{};
};

} // namespace cybel
#endif
