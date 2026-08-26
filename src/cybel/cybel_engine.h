/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_CYBEL_ENGINE_H_
#define CYBEL_CYBEL_ENGINE_H_

#include "cybel/global.h"

#include "cybel/assets/asset_man.h"
#include "cybel/audio/audio_player.h"
#include "cybel/chrono/duration.h"
#include "cybel/chrono/timer.h"
#include "cybel/game.h"
#include "cybel/gfx/color.h"
#include "cybel/gfx/image.h"
#include "cybel/io/file_sys.h"
#include "cybel/math/size.h"
#include "cybel/renderer/viewport.h"
#include "cybel/scenes/scene_man.h"
#include "cybel/text/text_util.h"
#include "cybel/wraps/sdl.h"

#include <atomic>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

namespace cybel {

struct SceneContext;

class CybelEngine final {
public:
  static constexpr int kFallbackWidth = 1600;
  static constexpr int kFallbackHeight = 900;
  static constexpr int kFallbackFps = 60;

  struct Config final {
    std::string title{};
    float scale_factor = 0.0f;
    Size2i size{kFallbackWidth,kFallbackHeight};
    Size2i target_size{0,0};

    int fps = kFallbackFps;
    bool vsync = true;
    Color4f clear_color = ColorConsts::kBlack;

    /// All:
    ///   IMG_INIT_AVIF | IMG_INIT_JPG  | IMG_INIT_JXL | IMG_INIT_PNG |
    ///   IMG_INIT_TIF  | IMG_INIT_WEBP
    ///
    /// See: https://wiki.libsdl.org/SDL2_image/IMG_Init
    int image_types = IMG_INIT_PNG;

    /// All:
    ///   MIX_INIT_FLAC | MIX_INIT_MID  | MIX_INIT_MOD     | MIX_INIT_MP3 |
    ///   MIX_INIT_OGG  | MIX_INIT_OPUS | MIX_INIT_WAVPACK
    ///
    /// For MIDI on Linux, need to install:
    ///   timidity++ libtimidity-devel
    ///
    /// See: https://wiki.libsdl.org/SDL2_mixer/Mix_Init
    int music_types = MIX_INIT_OGG;
  };

  static CybelEngine& init(const Config& config);
  ~CybelEngine() noexcept = default;

  CybelEngine(const CybelEngine& other) = delete;
  CybelEngine& operator=(const CybelEngine& other) = delete;

  CybelEngine(CybelEngine&& other) noexcept = delete;
  CybelEngine& operator=(CybelEngine&& other) noexcept = delete;

  template <typename T,typename... Args>
  void run(Args&&... args);
  void run(std::unique_ptr<Game> game);
  void request_stop();
  void nav_back_in_web();

  static void show_error(const std::string& error);
  template <typename... Args>
  static void show_error(std::format_string<Args...> error_fmt,Args&&... error_args);
  static void show_error(const std::string& title,const std::string& error);
  template <typename... Args>
  static void show_error(const std::string& title,std::format_string<Args...> error_fmt,Args&&... error_args);

  void sync_size(bool force = true);
  void resize(const Size2i& size,bool force = true);

  void set_icon(const Image& img);
  void set_title(const std::string& title);
  void reset_title();
  void set_fullscreen(bool fullscreen,bool windowed = true);
  void set_cursor_visible(bool visible);
  void set_vsync(bool enable);
  void set_logic_running(bool running);

  const std::string& title() const;
  bool is_fullscreen() const;
  bool is_cursor_visible() const;
  bool is_vsync() const;
  bool is_logic_running() const;

  FileSys& file_sys();
  const FileSys& file_sys() const;
  Game& game();
  const Game& game() const;
  SceneMan& scenes();
  const SceneMan& scenes() const;
  InputMan& input();
  const InputMan& input() const;
  AssetMan& assets();
  const AssetMan& assets() const;
  Renderer& renderer();
  const Renderer& renderer() const;
  AudioPlayer& audio();
  const AudioPlayer& audio() const;

  const Viewport& view() const;
  int target_fps() const;
  const Duration& target_dpf() const;
  const FrameDelta& delta() const;
  float avg_fps() const;

private:
  /// This is necessary for RAII, since CybelEngine() ctor can throw an exception.
  /// I decided to do this over using `unique_ptr`s or individual wrappers.
  class EngineCore final {
  public:
    SDL_Window* window = nullptr;
    SDL_GLContext gl_context = nullptr;

    explicit EngineCore() noexcept = default;
    ~EngineCore() noexcept;

    EngineCore(const EngineCore& other) = delete;
    EngineCore& operator=(const EngineCore& other) = delete;

    EngineCore(EngineCore&& other) noexcept = delete;
    EngineCore& operator=(EngineCore&& other) noexcept = delete;
  };

  static inline std::atomic<bool> is_init_ = false;
  static inline std::string title_{"Cybel Engine"};

  // NOTE: The variables in this section must be defined first so that their dtors are called last.
  EngineCore core_{};
  std::unique_ptr<AudioPlayer> audio_player_{};

  int target_fps_ = 0;
  Duration target_dpf_{};
  float avg_fps_{};
  bool is_vsync_{};

  std::unique_ptr<FileSys> file_sys_{};
  std::unique_ptr<AssetMan> asset_man_{};
  std::unique_ptr<Renderer> renderer_{};
  std::unique_ptr<InputMan> input_man_{};

  std::unique_ptr<Game> game_{};
  SceneMan scene_man_{
    [this](scene_id_t id) { return build_scene(id); },
    [this](Scene& scene) { on_scene_enter(scene); },
    [this](Scene& scene) { on_scene_exit(scene); },
  };
  std::unique_ptr<SceneContext> scene_ctx_{};

  bool is_running_ = false;
  bool is_logic_running_ = true;
  Timer frame_timer_{};
  FrameDelta frame_delta_{};

  explicit CybelEngine(Config config);

  void init_hints();
  void init_config(Config& config);
  static Size2i calc_scaled_view(const Size2i& view,float scale_factor,const Size2i& target_size);
  void init_gui(const Config& config);
  void init_gpu_context();
  void check_versions() const;

  bool run_frame();

#if defined(__EMSCRIPTEN__)
  static void run_web_frame(void* user_data);
  static bool on_webgl_context_change(int event_type,const void* reserved,void* user_data);
#endif

  void on_gpu_context_loss();
  void on_gpu_context_restore();
  void on_gpu_gfx_reload();

  SceneBag build_scene(scene_id_t id);
  void on_scene_enter(Scene& scene);
  void on_scene_exit(Scene& scene);

  void start_frame_timer();
  void stop_frame_timer();
  void handle_events();
  void handle_core_events_only();
  void on_input_event(input_id_t input_id);
  void handle_input();

  static void show_error(const std::string& title,const std::string& error,SDL_Window* window);
};

template <typename T,typename... Args>
void CybelEngine::run(Args&&... args) {
  run(std::make_unique<T>(std::forward<Args>(args)...));
}

template <typename... Args>
void CybelEngine::show_error(std::format_string<Args...> error_fmt,Args&&... error_args) {
  show_error(TextUtil::fmt(error_fmt,std::forward<Args>(error_args)...));
}

template <typename... Args>
void CybelEngine::show_error(const std::string& title,std::format_string<Args...> error_fmt,
                             Args&&... error_args) {
  show_error(title,TextUtil::fmt(error_fmt,std::forward<Args>(error_args)...));
}

} // namespace cybel
#endif
