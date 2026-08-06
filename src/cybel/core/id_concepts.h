/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_CORE_ID_CONCEPTS_H_
#define CYBEL_CORE_ID_CONCEPTS_H_

#include "cybel/global.h"

namespace cybel {

template <typename T,typename IdT>
concept IdLike = requires(T t) {
  static_cast<IdT>(t);
};

} // namespace cybel
#endif
