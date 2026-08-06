/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2026 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_METRICS_METRIC_MAN_H_
#define CYBEL_METRICS_METRIC_MAN_H_

#include "cybel/global.h"

#include "cybel/chrono/duration.h"
#include "cybel/chrono/timer.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

#if defined(CYBEL_METRICS)

  #define CYBEL_CONCAT_IMP(a,b) a##b
  #define CYBEL_CONCAT(a,b) CYBEL_CONCAT_IMP(a,b)

  #define CYBEL_METRICS_PROFILE_SCOPE(name) \
    [[maybe_unused]] const auto CYBEL_CONCAT(cybel_scope_profiler_,__LINE__) = []() { \
      static const auto cybel_scope_profiler_id = cybel::MetricMan::it().register_profiler(name); \
      return cybel::MetricMan::it().profile_scope(cybel_scope_profiler_id); \
    }()

  #define CYBEL_METRICS_COUNT(name,count) \
    do { \
      static const auto cybel_counter_id = cybel::MetricMan::it().register_counter(name); \
      cybel::MetricMan::it().inc_count(cybel_counter_id,count); \
    } while(false)

  #define CYBEL_METRICS_END_FRAME() \
    do { \
      cybel::MetricMan::it().end_frame(); \
    } while(false)

#else // !CYBEL_METRICS

  #define CYBEL_METRICS_PROFILE_SCOPE(name)
  #define CYBEL_METRICS_COUNT(name,count)
  #define CYBEL_METRICS_END_FRAME()

#endif // CYBEL_METRICS

namespace cybel {

class MetricMan final {
public:
  class ScopeProfiler final {
  public:
    ~ScopeProfiler() noexcept;

    ScopeProfiler(const ScopeProfiler& other) = default;
    ScopeProfiler& operator=(const ScopeProfiler& other) = default;

    ScopeProfiler(ScopeProfiler&& other) noexcept = default;
    ScopeProfiler& operator=(ScopeProfiler&& other) noexcept = default;

  private:
    friend class MetricMan;

    explicit ScopeProfiler(MetricMan& metric_man,std::size_t id);

    std::reference_wrapper<MetricMan> metric_man_;
    std::size_t id_{};
  };

  static double calc_exp_mov_avg(double em_avg,double new_value);
  static float calc_exp_mov_avg(float em_avg,float new_value);
  static Duration calc_exp_mov_avg(const Duration& em_avg,const Duration& new_value);

  static MetricMan& it();

  ~MetricMan() noexcept = default;

  MetricMan(const MetricMan& other) = delete;
  MetricMan& operator=(const MetricMan& other) = delete;

  MetricMan(MetricMan&& other) noexcept = delete;
  MetricMan& operator=(MetricMan&& other) noexcept = delete;

  [[nodiscard]] std::size_t register_profiler(std::string_view name);
  [[nodiscard]] std::size_t register_counter(std::string_view name);

  [[nodiscard]] ScopeProfiler profile_scope(std::size_t id);
  void inc_count(std::size_t id,std::uint32_t count);

  void end_frame();

private:
  struct Profiler final {
    std::string name{};
    Timer timer{};

    Duration total{};
    std::uint32_t count{};
    Duration em_avg{}; /// Exponential Moving Average.

    Duration life_total{};
    std::uint32_t life_count{};
    Duration life_em_avg{};
  };

  struct Counter final {
    std::string name{};
    std::uint32_t count{};

    std::uint32_t total{};
    std::uint32_t frame_count{};
    double em_avg{};

    std::uint32_t life_total{};
    // Store inside of Counter (instead of in MetricMan), in case add a Counter later after several frames.
    std::uint32_t life_frame_count{};
    double life_em_avg{};
  };

  /// For Exponential Moving Average. Usually from 0.1 to 0.3.
  static constexpr float kEmAvgSmoothingFactor = 0.3f;
  static constexpr Duration kPrintAndResetInterval = Duration::from_secs(3.0);

  std::vector<Profiler> profilers_{};
  std::vector<Counter> counters_{};

  Timer print_and_reset_timer_{true};
  std::size_t max_name_len_ = 1;

  explicit MetricMan() = default;

  void begin_profile(std::size_t id);
  void end_profile(std::size_t id);
};

} // namespace cybel
#endif
