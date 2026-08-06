
#include <cybel/cybel_engine.h>
#include <cybel/game.h>

#include <cybel/chrono/duration.h>
#include <cybel/chrono/ticker.h>
#include <cybel/core/cybel_error.h>
#include <cybel/gfx/color.h>
#include <cybel/math/size.h>
#include <cybel/scenes/scene_context.h>
#include <cybel/text/text_util.h>

#include <iostream>
#include <string>

using namespace cybel;

class MyGame final : public Game {
public:
  void on_game_start([[maybe_unused]] CybelEngine& engine,SceneContext& ctx) override {
    ctx.assets.shrink_assets(); // No assets.

    // TODO: Set to fullscreen if want.
    //engine.set_fullscreen(true);
    //engine.set_cursor_visible(false);

    std::cout << "> Start Game!" << std::endl;
  }

  void on_scene_resize([[maybe_unused]] Renderer& ren,SceneContext& ctx) override {
    print_stats(ctx);
  }

  void update_scene_logic(const FrameDelta& delta,SceneContext& ctx) override {
    if(print_stats_ticker_.tick(delta)) {
      print_stats(ctx);
    }
  }

private:
  // Every 1s, print stats.
  ChronoTicker print_stats_ticker_{Duration::from_secs(1.0f),TickerFlag::kLoop | TickerFlag::kStart};

  void print_stats(const SceneContext& ctx) {
    std::cout << TextUtil::fmt(
      "\r> Window Size: {:11} | FPS: {:8.2f}\t",
      TextUtil::fmt("{}x{}",ctx.view.size.w,ctx.view.size.h),
      ctx.engine.avg_fps()
    );

    // `\r` doesn't work in Web output.
#if defined(__EMSCRIPTEN__)
    std::cout << std::endl;
#else
    std::cout << std::flush;
#endif
  }
};

int main() {
  try {
    CybelEngine& engine = CybelEngine::init(CybelEngine::Config{
      .title = "00 Window | Cybel Engine",

      // Make the window 50% of the screen size, instead of using `size`.
      .scale_factor = 0.50f,            // default: (not set)
      //.size = Size2i{800,600},        // default: 1600x900 (if `scale_factor` not set)

      // For 2D scaling only.
      .target_size = Size2i{800,600},   // default: (copies `size`/`scale_factor`)

      .fps = 110,                       // default: 60
      .vsync = false,                   // default: true
      .clear_color = Color4f::kCopper,  // default: Black
    });

    engine.run<MyGame>();
  } catch(const CybelError& e) {
    CybelEngine::show_error(e.what());
    return 1;
  }
}
