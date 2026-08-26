/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_CORE_STRING_MAP_H_
#define CYBEL_CORE_STRING_MAP_H_

#include "cybel/global.h"

#include <cstddef>

// IWYU pragma: begin_exports
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <unordered_map>
// IWYU pragma: end_exports

namespace cybel {

/// See example at bottom:
/// - https://en.cppreference.com/cpp/container/unordered_map/find
struct StringViewHash final {
  using is_transparent = void;

  std::size_t operator()(std::string_view str) const noexcept {
    return std::hash<std::string_view>{}(str);
  }
};

template <typename Value,typename KeyEqual = std::equal_to<>>
using StringHashMap = std::unordered_map<std::string,Value,StringViewHash,KeyEqual>;

/// See example at bottom:
/// - https://en.cppreference.com/cpp/container/map/find
template <typename Value,typename Compare = std::less<>>
using StringTreeMap = std::map<std::string,Value,Compare>;

} // namespace cybel
#endif
