/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2024 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#ifndef CYBEL_RENDERER_RENDERER_H_
#define CYBEL_RENDERER_RENDERER_H_

#include "cybel/global.h"

#include "cybel/gfx/color.h"
#include "cybel/gfx/font_atlas.h"
#include "cybel/gfx/sprite.h"
#include "cybel/gfx/sprite_atlas.h"
#include "cybel/gfx/texture.h"
#include "cybel/math/pos.h"
#include "cybel/math/size.h"
#include "cybel/renderer/gpu_context_key.h"
#include "cybel/renderer/quad_command.h"
#include "cybel/renderer/viewport.h"
#include "cybel/wraps/opengl.h"

#include <cstddef>
#include <functional>
#include <initializer_list>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace cybel {

/// The begin_/end_*() functions do not preserve the previous states when nesting.
/// This is by design.
///
/// Alternatively, the wrap_*() functions do preserve the previous states when nesting.
class Renderer {
public:
  class TextureWrapper final {
  public:
    Renderer& ren;
    const Texture& texture;
    Pos4f src{};

    explicit TextureWrapper(Renderer& ren,const Texture& texture,const Pos4f& src);

    TextureWrapper& draw_quad(const Pos3i& pos);
    TextureWrapper& draw_quad(const Pos3i& pos,const Size2i& size);
  };

  class SpriteWrapper final {
  public:
    Renderer& ren;
    const Sprite& sprite;

    explicit SpriteWrapper(Renderer& ren,const Sprite& sprite);

    SpriteWrapper& draw_quad(const Pos3i& pos);
    SpriteWrapper& draw_quad(const Pos3i& pos,const Size2i& size);
  };

  class SpriteAtlasWrapper final {
  public:
    Renderer& ren;
    const SpriteAtlas& atlas;

    explicit SpriteAtlasWrapper(Renderer& ren,const SpriteAtlas& atlas);

    SpriteAtlasWrapper& draw_quad(std::size_t index,const Pos3i& pos);
    SpriteAtlasWrapper& draw_quad(std::size_t index,const Pos3i& pos,const Size2i& size);
    SpriteAtlasWrapper& draw_quad(const Pos2i& cell,const Pos3i& pos);
    SpriteAtlasWrapper& draw_quad(const Pos2i& cell,const Pos3i& pos,const Size2i& size);
  };

  class FontAtlasWrapper final {
  public:
    Renderer& ren;
    const FontAtlas& font;
    Pos3i init_pos{};
    Pos3i pos{};
    Size2i rune_size{};
    Size2i spacing{};

    explicit FontAtlasWrapper(Renderer& ren,const FontAtlas& font,const Pos3i& pos,const Size2i& rune_size,
                              const Size2i& spacing);

    FontAtlasWrapper& draw_bg(const Color4f& color,const Size2i& str_size);

    FontAtlasWrapper& print();
    FontAtlasWrapper& print(char32_t rune);
    FontAtlasWrapper& print(std::string_view str);
    FontAtlasWrapper& print_blanks(int count);

    /// Prints formatted text:
    /// - Replaces `{}` with the next arg from `args`, if there is one.
    /// - Colors `{<color> text }` with the `color`.
    ///   - NOTE: You must use a space at the end before the curly brace: ` }`.
    ///   - If <color> starts with `0x` (zero) or `0X`, then it's parsed as an RGB or RGBA hex value:
    ///     - `{0x112233 text } and {0x11223344 text }`
    ///   - Else, <color> is fetched from Renderer.font_color(), if it exists:
    ///     - `{green text }`
    ///
    /// Notes:
    /// - Escape `{` with 2 `{{` or `}` with 2 `}}`:
    ///   - `This {{is }} escaped: {{}}.`
    /// - Shouldn't fail on invalid text, number of args, colors, etc.
    FontAtlasWrapper& print_fmt(std::string_view fmt,std::initializer_list<std::string_view> args = {});

    FontAtlasWrapper& puts();
    FontAtlasWrapper& puts(char32_t rune);
    FontAtlasWrapper& puts(std::string_view str);
    FontAtlasWrapper& puts_blanks(int count);

    /// @copydoc print_fmt(std::string_view,std::initializer_list<std::string_view>)
    FontAtlasWrapper& puts_fmt(std::string_view fmt,std::initializer_list<std::string_view> args = {});

    Size2i calc_total_size(const Size2i& str_size) const;

    void set_bg_padding(const Size2i& padding);

    const Size2i& bg_padding() const;

  private:
    Size2i bg_padding_{};
  };

  using WrapCallback = std::function<void()>;
  using WrapTextureCallback = std::function<void(TextureWrapper&)>;
  using WrapSpriteCallback = std::function<void(SpriteWrapper&)>;
  using WrapSpriteAtlasCallback = std::function<void(SpriteAtlasWrapper&)>;
  using WrapFontAtlasCallback = std::function<void(FontAtlasWrapper&)>;

  static constexpr Pos3f kDefaultRotationAxis{0.0f,0.0f,1.0f};

  static std::unique_ptr<Renderer> build(const Size2i& size,const Size2i& target_size,
                                         const Color4f& clear_color);

  explicit Renderer(const Size2i& size,const Size2i& target_size,const Color4f& clear_color);
  virtual ~Renderer() noexcept = default;

  Renderer(const Renderer& other) = delete;
  Renderer& operator=(const Renderer& other) = delete;

  Renderer(Renderer&& other) noexcept = delete;
  Renderer& operator=(Renderer&& other) noexcept = delete;

  virtual void on_gpu_context_loss(GpuContextKey);
  virtual void on_gpu_context_restore(GpuContextKey);
  virtual void on_gpu_gfx_reload(GpuContextKey);

  virtual void resize(const Size2i& size);
  void clear_view();

  virtual Renderer& begin_2d_scene() = 0;
  virtual Renderer& begin_3d_scene() = 0;

  Renderer& begin_auto_center_scale();
  Renderer& begin_auto_anchor_scale(const Pos2f& anchor);
  Renderer& begin_auto_scale();
  Renderer& end_scale();

  Renderer& begin_add_blend();
  Renderer& end_blend();
  Renderer& wrap_add_blend(const WrapCallback& callback);

  virtual Renderer& begin_color(const Color4f& color);
  virtual Renderer& end_color();
  Renderer& wrap_color(const Color4f& color,const WrapCallback& callback);

  Renderer& begin_rotate(const Pos3i& pos,float angle_degrees,const Pos3f& axis = kDefaultRotationAxis);
  Renderer& end_rotate();
  Renderer& wrap_rotate(const Pos3i& pos,float angle_degrees,const WrapCallback& callback);

  Renderer& draw_quad(const Pos3i& pos,const Size2i& size);
  Renderer& draw_quad(const Pos4f& src,const Pos3i& pos,const Size2i& size);

  Renderer& begin_texture(const Texture& texture);
  virtual Renderer& end_texture();
  Renderer& wrap_texture(const Texture& texture,const WrapTextureCallback& callback);
  Renderer& wrap_texture(const Texture& texture,const Pos4f& src,const WrapTextureCallback& callback);

  Renderer& wrap_sprite(const Sprite& sprite,const WrapSpriteCallback& callback);
  Renderer& wrap_sprite_atlas(const SpriteAtlas& atlas,const WrapSpriteAtlasCallback& callback);

  Renderer& wrap_font_atlas(const FontAtlas& font,const Pos3i& pos,const WrapFontAtlasCallback& callback);
  Renderer& wrap_font_atlas(const FontAtlas& font,const Pos3i& pos,const Size2i& rune_size,
                            const WrapFontAtlasCallback& callback);
  Renderer& wrap_font_atlas(const FontAtlas& font,const Pos3i& pos,const Size2i& rune_size,
                            const Size2i& spacing,const WrapFontAtlasCallback& callback);

  virtual void translate_model_matrix(const Pos3f& pos) = 0;
  void rotate_model_matrix(float angle_degrees);
  virtual void rotate_model_matrix(float angle_degrees,const Pos3f& axis) = 0;
  virtual void update_model_matrix();
  virtual void push_model_matrix() = 0;
  virtual void pop_model_matrix() = 0;

  virtual GLuint gen_quad_commands(int count) = 0;
  virtual void delete_quad_commands(GLuint id,int count) = 0;
  virtual void compile_quad_command(GLuint id,int index,const QuadCommand& quad) = 0;
  virtual void draw_quad_command(GLuint id,int index) = 0;

  virtual void flush_draws() = 0;

  void set_font_color(const std::string& name,const Color4f& color);

  const Viewport& view() const;

  const Color4f& clear_color() const;

  Color4f* font_color(const std::string& name);

protected:
  Color4f color_ = Color4f::kWhite;
  GLuint tex_handle_ = 0;

  virtual Renderer& draw_quad(const Pos5f& bounds) = 0;
  virtual Renderer& draw_quad(const Pos4f& src,const Pos5f& bounds) = 0;

  virtual Renderer& begin_texture(GLuint handle);

private:
  struct BlendMode final {
    GLenum equation{};
    GLenum src_factor{};
    GLenum dest_factor{};

    bool operator==(const BlendMode& other) const = default;
  };

  static constexpr BlendMode kDefaultBlendMode{GL_FUNC_ADD,GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA};
  static constexpr BlendMode kAddBlendMode{GL_FUNC_ADD,GL_ONE,GL_ONE};

  Viewport view_{};
  Pos2f scale_{1.0f,1.0f};
  float aspect_scale_ = 1.0f;
  Pos2f offset_{0.0f,0.0f};

  Color4f clear_color_{};
  BlendMode blend_mode_{};

  std::unordered_map<std::string,Color4f> font_colors_{};

  void reinit_gpu();

  Renderer& begin_blend(const BlendMode& mode);
  /// Use to avoid virtual call in ctor.
  void set_blend(const BlendMode& mode);

  Renderer& wrap_texture(GLuint handle,const WrapCallback& callback);

  Pos5f build_scaled_bounds(const Pos3i& pos,const Size2i& size) const;
};

} // namespace cybel
#endif
