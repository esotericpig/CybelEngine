/*
 * This file is part of Cybel Engine.
 * Copyright (c) 2025 Bradley Whited
 *
 * SPDX-License-Identifier: MPL-2.0
 */

#include "asset_man.h"

#include "cybel/assets/asset_loader.h"

#include <ranges>

namespace cybel {

AssetMan::AssetMan(bool is_audio_alive,OnAssetsReload on_gpu_gfx_reload)
  : is_audio_alive_{is_audio_alive},on_gpu_gfx_reload_{std::move(on_gpu_gfx_reload)} {}

void AssetMan::add_asset_dir(const std::filesystem::path& dir) {
  std::error_code ec{};
  // NOTE: Don't use canonical() in case the dir is created later during refresh.
  //       Also, add a trailing slash so that dirs equal.
  const auto abs_dir = absolute(dir / "",ec).lexically_normal();

  if(ec != std::error_code{}) {
    std::cerr << "[WARN] Invalid Asset folder `" << dir << "` => `" << abs_dir << '`'
              << "; error [" << ec << "]: " << ec.message() << '.' << std::endl;
    return;
  }

  // Already added? (Slow, but fine, as we want insertion order.)
  if(std::ranges::find(asset_dirs_,abs_dir) != asset_dirs_.end()) { return; }

  asset_dirs_.push_back(abs_dir);
}

void AssetMan::add_asset_dirs(std::initializer_list<std::filesystem::path> dirs,
                              const std::filesystem::path& sub_dir) {
  for(const auto& dir: dirs) {
    add_asset_dir(dir / sub_dir);
  }
}

void AssetMan::load_assets(std::shared_ptr<AssetLoader> asset_loader) {
  if(asset_loader_) { throw CybelError{"Multiple Asset Loaders are not currently supported."}; }

  if(!asset_loader) {
    // This Game doesn't use assets.
    shrink_assets();
    return;
  }

  asset_loader_ = std::move(asset_loader);
  reload_assets();
}

void AssetMan::reload_assets() {
  reload_gfx();
  reload_audio();
}

void AssetMan::shrink_assets() {
  std::apply(
    [](auto&... asset_bag) {
      (asset_bag.shrink(),...);
    },
    asset_bags_
  );
  std::apply(
    [](auto&... asset_bag) {
      (asset_bag.shrink(),...);
    },
    ghost_asset_bags_
  );
}

void AssetMan::reload_gfx() {
  reload_cpu_gfx();
  reload_gpu_gfx();
}

void AssetMan::reload_cpu_gfx() {
  constexpr CpuAssetTypes cpu{};

  if(!asset_loader_) {
    shrink_assets(cpu,asset_bags_);
    return;
  }

  reset_assets(cpu,asset_bags_);

  CpuGfxLoader loader{AssetManKey{},*this};
  asset_loader_->load_cpu_gfx(*this,loader);

  shrink_assets(cpu,asset_bags_);
  check_assets(cpu,asset_bags_);
}

void AssetMan::reload_gpu_gfx() {
  constexpr GpuAssetTypes gpu{};
  constexpr GhostGpuAssetTypes ghost_gpu{};

  if(!asset_loader_) {
    shrink_assets(gpu,asset_bags_);
    shrink_assets(ghost_gpu,ghost_asset_bags_);
    return;
  }

  reset_assets(gpu,asset_bags_);
  reset_assets(ghost_gpu,ghost_asset_bags_);

  GpuGfxLoader loader{AssetManKey{},*this};
  asset_loader_->load_gpu_gfx(*this,loader);

  shrink_assets(gpu,asset_bags_);
  shrink_assets(ghost_gpu,ghost_asset_bags_);

  check_assets(gpu,asset_bags_);
  check_assets(ghost_gpu,ghost_asset_bags_);

  if(on_gpu_gfx_reload_) { on_gpu_gfx_reload_(); }
}

void AssetMan::reload_audio() {
  constexpr AudioAssetTypes audio{};

  if(!asset_loader_ || !is_audio_alive_) {
    shrink_assets(audio,asset_bags_);
    return;
  }

  reset_assets(audio,asset_bags_);

  AudioLoader loader{AssetManKey{},*this};
  asset_loader_->load_audio(*this,loader);

  shrink_assets(audio,asset_bags_);
  check_assets(audio,asset_bags_);
}

void AssetMan::on_gpu_context_loss(GpuContextKey) {
  zombify_assets(ZombieGpuAssetTypes{},ghost_asset_bags_);
  zombify_assets(ZombieGpuAssetTypes{},asset_bags_);

  missing_texture_.zombify(AssetManKey{});
}

void AssetMan::on_gpu_context_restore(GpuContextKey) {
  missing_texture_ = Texture{AssetManKey{},missing_image_,Texture::Config{}};

  reload_gpu_gfx();
}

void AssetMan::set_fail_on_audio_error(bool fail) { fail_on_audio_error_ = fail; }

const std::vector<std::filesystem::path>& AssetMan::asset_dirs() const { return asset_dirs_; }

FontAtlas& AssetMan::missing_font_atlas() { return *std::get<AssetPtr<FontAtlas>>(missing_gfx_assets_); }

} // namespace cybel
