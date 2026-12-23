// Added by NightcapBrothers.
#include "ui/game_menu.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <fontconfig/fontconfig.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "runtime/hud_font.h"
#include "runtime/hud_panel_layers.h"
#include "ui/settings_model.h"
#include "ui/theme_colors.h"
#include "ui/translate.h"
#include "window/host_event_hook.h"

namespace nightcap::ui {
namespace {

using mocktail::runtime::HudPanelLayers;
using mocktail::ui::FFlagsDocument;
using mocktail::ui::Setting;
using mocktail::ui::SettingKind;
using mocktail::ui::SettingsDocument;

constexpr char kLayer[] = "nightcap-game-menu";
constexpr SDL_Scancode kMenuKey = SDL_SCANCODE_F8;

// Rows in order. The live ones come first.
constexpr std::string_view kRowKeys[] = {
    "overlay.fps",         "overlay.ping",
    "overlay.performance", "overlay.position",
    "potato_mode",         "resolution",
    "window.fill_screen",  "graphics.texture_detail",
    "graphics.backend",
};

constexpr SDL_Color kInk{255, 255, 255, 255};
constexpr SDL_Color kMuted{178, 172, 194, 255};
constexpr SDL_Color kNotice{245, 197, 66, 255};

// Sizes in units of the design, times the scale that fits the window.
constexpr float kWidth = 400.0F;
constexpr float kPad = 14.0F;
constexpr float kTitle = 34.0F;
constexpr float kHeading = 22.0F;
constexpr float kRow = 25.0F;
constexpr float kFooter = 44.0F;

SDL_Color Sdl(const Rgb& color, Uint8 alpha = 255) {
  const auto part = [](double value) {
    return static_cast<Uint8>(std::lround(value * 255));
  };
  return {part(color.r), part(color.g), part(color.b), alpha};
}

const Setting* FindSetting(std::string_view key) {
  for (const auto& page : mocktail::ui::SettingsPages()) {
    for (const auto& group : page.groups) {
      for (const Setting& setting : group.settings) {
        if (setting.key == key) return &setting;
      }
    }
  }
  return nullptr;
}

class GameMenu {
 public:
  explicit GameMenu(std::filesystem::path config_file)
      : config_file_(std::move(config_file)),
        fflags_file_(config_file_.parent_path() / "fflags.json") {
    for (const std::string_view key : kRowKeys) {
      if (const Setting* setting = FindSetting(key)) rows_.push_back(setting);
    }
  }

  bool Handle(const SDL_Event& event, SDL_Window* window) {
    switch (event.type) {
      case SDL_EVENT_KEY_DOWN:
        return OnKeyDown(event.key, window);
      case SDL_EVENT_KEY_UP:
        // Roblox gets the release of a key it saw go down, so walking stops.
        return held_keys_.erase(event.key.scancode) != 0;
      case SDL_EVENT_TEXT_INPUT:
      case SDL_EVENT_TEXT_EDITING:
        return open_;
      case SDL_EVENT_MOUSE_WHEEL:
        if (open_ && event.wheel.y != 0) {
          Move(event.wheel.y > 0 ? -1 : 1);
          Draw(window);
        }
        return open_;
      case SDL_EVENT_MOUSE_MOTION:
        // A locked mouse turns the camera; a free one moves Roblox's pointer.
        return open_ && SDL_GetWindowRelativeMouseMode(window);
      case SDL_EVENT_MOUSE_BUTTON_DOWN:
        if (!open_) return false;
        held_buttons_.insert(event.button.button);
        OnClick(event.button, window);
        return true;
      case SDL_EVENT_MOUSE_BUTTON_UP:
        return held_buttons_.erase(event.button.button) != 0;
      case SDL_EVENT_WINDOW_FOCUS_LOST:
        held_keys_.clear();
        held_buttons_.clear();
        return false;
      case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        if (open_) Draw(window);
        return false;
      default:
        return false;
    }
  }

 private:
  bool OnKeyDown(const SDL_KeyboardEvent& key, SDL_Window* window) {
    if (key.scancode == kMenuKey) {
      held_keys_.insert(key.scancode);
      if (!key.repeat) open_ ? Close() : Open(window);
      return true;
    }
    if (!open_) return false;
    // F11 stays the fullscreen key.
    if (key.scancode == SDL_SCANCODE_F11) return false;
    held_keys_.insert(key.scancode);
    switch (key.scancode) {
      case SDL_SCANCODE_ESCAPE:
        Close();
        return true;
      case SDL_SCANCODE_UP:
      case SDL_SCANCODE_W:
        Move(-1);
        break;
      case SDL_SCANCODE_DOWN:
      case SDL_SCANCODE_S:
        Move(1);
        break;
      case SDL_SCANCODE_LEFT:
      case SDL_SCANCODE_A:
        if (!key.repeat) Change(-1);
        break;
      case SDL_SCANCODE_RIGHT:
      case SDL_SCANCODE_D:
      case SDL_SCANCODE_RETURN:
      case SDL_SCANCODE_KP_ENTER:
      case SDL_SCANCODE_SPACE:
        if (!key.repeat) Change(1);
        break;
      default:
        return true;
    }
    Draw(window);
    return true;
  }

  void OnClick(const SDL_MouseButtonEvent& button, SDL_Window* window) {
    if (SDL_GetWindowRelativeMouseMode(window)) return;
    const float density = SDL_GetWindowPixelDensity(window);
    const float x = button.x * density - left_;
    const float y = button.y * density - top_;
    if (x < 0 || x >= width_) return;
    for (std::size_t index = 0; index < row_tops_.size(); ++index) {
      if (y < row_tops_[index] || y >= row_tops_[index] + kRow * scale_) {
        continue;
      }
      picked_ = index;
      Change(button.button == SDL_BUTTON_RIGHT ? -1 : 1);
      Draw(window);
      return;
    }
  }

  void Open(SDL_Window* window) {
    notice_.clear();
    failed_ = false;
    Load();
    open_ = true;
    Draw(window);
  }

  void Close() {
    open_ = false;
    HudPanelLayers::Remove(kLayer);
  }

  // Read again each time, so a change made in the launcher is not undone.
  bool Load() {
    std::string error;
    document_ = std::make_unique<SettingsDocument>(config_file_);
    if (document_->Load(&error)) {
      SetLanguage(document_->Value(kLanguageKey));
      const ThemeColors theme = ThemeFrom(document_->Value(kMainColorKey),
                                          document_->Value(kSecondColorKey));
      panel_ = Sdl(Mix({0.035, 0.035, 0.05}, theme.main, 0.06), 245);
      picked_fill_ = Sdl(theme.main);
      picked_ink_ = Sdl(InkOn(theme.main));
      on_ = Sdl(OnDark(theme.second));
      return true;
    }
    Fail(error);
    return false;
  }

  void Fail(const std::string& error) {
    failed_ = true;
    notice_ = "Not saved: " + error;
    std::fprintf(stderr, "  [game-menu] %s\n", error.c_str());
  }

  void Move(int step) {
    const int count = static_cast<int>(rows_.size());
    picked_ = static_cast<std::size_t>(
        (static_cast<int>(picked_) + step + count) % count);
  }

  bool IsOn(const Setting& setting) const {
    return setting.kind == SettingKind::kPotato
               ? mocktail::ui::PotatoModeOn(fflags_file_)
               : mocktail::ui::ToggleState(setting,
                                           document_->Value(setting.key));
  }

  static bool IsSwitch(const Setting& setting) {
    return setting.kind == SettingKind::kPotato ||
           setting.kind == SettingKind::kToggle;
  }

  std::string ValueOf(const Setting& setting) const {
    return setting.kind == SettingKind::kResolution
               ? document_->Resolution()
               : document_->Value(setting.key);
  }

  std::string Shown(const Setting& setting) const {
    if (IsSwitch(setting)) return Tr(IsOn(setting) ? "ON" : "OFF");
    const std::string value = ValueOf(setting);
    const std::size_t index = mocktail::ui::ChoiceIndex(setting, value);
    return index == mocktail::ui::kNoChoice
               ? value
               : Tr(setting.choices[index].label);
  }

  void Change(int step) {
    if (!Load()) return;
    const Setting& setting = *rows_[picked_];
    std::string error;
    bool saved = false;
    if (setting.kind == SettingKind::kPotato) {
      FFlagsDocument fflags(fflags_file_);
      saved = fflags.Load(&error) &&
              mocktail::ui::SetPotatoMode(!IsOn(setting), document_.get(),
                                          &fflags, &error);
    } else if (setting.kind == SettingKind::kToggle) {
      saved = document_->Set(setting.key, IsOn(setting) ? "false" : "true",
                             &error);
    } else {
      const int count = static_cast<int>(setting.choices.size());
      const std::size_t now =
          mocktail::ui::ChoiceIndex(setting, ValueOf(setting));
      const int next = now == mocktail::ui::kNoChoice
                           ? 0
                           : (static_cast<int>(now) + step + count) % count;
      const std::string_view value =
          setting.choices[static_cast<std::size_t>(next)].value;
      saved = setting.kind == SettingKind::kResolution
                  ? document_->SetResolution(value, &error)
                  : document_->Set(setting.key, value, &error);
    }
    if (!saved) {
      Fail(error);
      return;
    }
    failed_ = false;
    if (setting.live) {
      if (!restart_needed_) notice_ = "Saved.";
    } else {
      restart_needed_ = true;
    }
    if (restart_needed_) notice_ = "Saved. Close and reopen the game to apply.";
  }

  bool OpenFont() {
    if (font_ != nullptr && font_scale_ == scale_) return true;
    if (!ttf_ready_) ttf_ready_ = TTF_Init();
    if (!ttf_ready_) return false;
    mocktail::runtime::CloseTtfFont(font_);
    const std::string file = mocktail::runtime::HudFontPath(
        "BuilderSans-Bold.otf", "sans-serif", FC_WEIGHT_BOLD);
    font_ = file.empty() ? nullptr
                         : mocktail::runtime::OpenTtfFont(
                               file.c_str(), std::max(8.0F, 14.0F * scale_));
    font_scale_ = scale_;
    return font_ != nullptr;
  }

  static void Fill(SDL_Surface* target, float x, float y, float width,
                   float height, SDL_Color color) {
    const SDL_Rect area{
        static_cast<int>(std::lround(x)), static_cast<int>(std::lround(y)),
        static_cast<int>(std::lround(width)),
        static_cast<int>(std::lround(height))};
    SDL_FillSurfaceRect(target, &area,
                        SDL_MapSurfaceRGBA(target, color.r, color.g, color.b,
                                           color.a));
  }

  // Text in the middle of a line `height` tall. A negative `x` is the
  // distance of the text's end from the right edge.
  void Write(SDL_Surface* target, const std::string& english, float x, float y,
             float height, SDL_Color color) {
    if (english.empty()) return;
    const std::string text = Tr(english);
    SDL_Surface* line =
        TTF_RenderText_Blended(font_, text.c_str(), 0, color);
    if (line == nullptr) return;
    SDL_Rect at{static_cast<int>(std::lround(
                    x >= 0 ? x : target->w + x - static_cast<float>(line->w))),
                static_cast<int>(std::lround(y + (height - line->h) / 2)), 0,
                0};
    SDL_BlitSurface(line, nullptr, target, &at);
    SDL_DestroySurface(line);
  }

  void Draw(SDL_Window* window) {
    int screen_width = 0;
    int screen_height = 0;
    if (!open_ || document_ == nullptr ||
        !SDL_GetWindowSizeInPixels(window, &screen_width, &screen_height) ||
        screen_width <= 0 || screen_height <= 0) {
      return;
    }
    const float design_height = kTitle + 2 * kHeading +
                                kRow * static_cast<float>(rows_.size()) +
                                kFooter;
    scale_ = std::min({1.6F, screen_width * 0.96F / kWidth,
                       screen_height * 0.96F / design_height});
    if (!OpenFont()) {
      std::fprintf(stderr, "  [game-menu] no font to draw the menu with\n");
      Close();
      return;
    }
    width_ = static_cast<int>(std::ceil(kWidth * scale_));
    const int height = static_cast<int>(std::ceil(design_height * scale_));
    left_ = (screen_width - width_) / 2;
    top_ = (screen_height - height) / 2;
    SDL_Surface* panel =
        SDL_CreateSurface(width_, height, SDL_PIXELFORMAT_RGBA32);
    if (panel == nullptr) return;
    const float pad = kPad * scale_;
    Fill(panel, 0, 0, static_cast<float>(width_), static_cast<float>(height),
         panel_);
    float y = 0;
    Write(panel, "NightcapBrothers", pad, y, kTitle * scale_, on_);
    Write(panel, "F8 closes", -pad, y, kTitle * scale_, kMuted);
    y += kTitle * scale_;
    row_tops_.clear();
    bool restart_heading = false;
    for (std::size_t index = 0; index < rows_.size(); ++index) {
      const Setting& setting = *rows_[index];
      if (index == 0 || (!setting.live && !restart_heading)) {
        restart_heading = !setting.live;
        Write(panel, setting.live ? "Changes now" : "Changes after a restart",
              pad, y, kHeading * scale_, kMuted);
        y += kHeading * scale_;
      }
      row_tops_.push_back(y);
      if (index == picked_) {
        Fill(panel, pad / 2, y, width_ - pad, kRow * scale_, picked_fill_);
      }
      const SDL_Color ink = index == picked_ ? picked_ink_ : kInk;
      Write(panel, std::string(setting.title), pad, y, kRow * scale_, ink);
      const bool lit = IsSwitch(setting) && IsOn(setting);
      Write(panel,
            IsSwitch(setting) ? Shown(setting) : "< " + Shown(setting) + " >",
            -pad, y, kRow * scale_, lit && index != picked_ ? on_ : ink);
      y += kRow * scale_;
    }
    const float line = kFooter * scale_ / 2;
    Write(panel, "Up / Down: choose     Left / Right: change", pad, y, line,
          kMuted);
    Write(panel, notice_, pad, y + line, line,
          failed_ || restart_needed_ ? kNotice : on_);
    std::vector<std::uint8_t> rgba(static_cast<std::size_t>(width_) * height *
                                   4);
    for (int row = 0; row < height; ++row) {
      std::memcpy(rgba.data() + static_cast<std::size_t>(row) * width_ * 4,
                  static_cast<const std::uint8_t*>(panel->pixels) +
                      static_cast<std::size_t>(row) * panel->pitch,
                  static_cast<std::size_t>(width_) * 4);
    }
    SDL_DestroySurface(panel);
    if (!HudPanelLayers::Publish(kLayer, screen_width, screen_height, left_,
                                 top_, width_, height, std::move(rgba))) {
      std::fprintf(stderr, "  [game-menu] no layer left; close a plugin\n");
      open_ = false;
    }
  }

  SDL_Color panel_{24, 22, 30, 242};
  SDL_Color picked_fill_{98, 0, 234, 255};
  SDL_Color picked_ink_ = kInk;
  SDL_Color on_{0, 200, 83, 255};
  std::filesystem::path config_file_;
  std::filesystem::path fflags_file_;
  std::vector<const Setting*> rows_;
  std::unique_ptr<SettingsDocument> document_;
  bool open_ = false;
  bool failed_ = false;
  bool restart_needed_ = false;
  std::string notice_;
  std::size_t picked_ = 0;
  std::set<SDL_Scancode> held_keys_;
  std::set<int> held_buttons_;
  bool ttf_ready_ = false;
  TTF_Font* font_ = nullptr;
  float font_scale_ = 0;
  float scale_ = 1;
  int left_ = 0;
  int top_ = 0;
  int width_ = 0;
  std::vector<float> row_tops_;
};

GameMenu* g_menu = nullptr;

}  // namespace

void InstallGameMenu(const std::filesystem::path& config_file) {
  if (g_menu != nullptr) return;
  // Lives as long as the process, like the window that calls it.
  g_menu = new GameMenu(config_file);
  mocktail::window::SetHostEventHook(
      [](const SDL_Event& event, SDL_Window* window) {
        return g_menu->Handle(event, window);
      });
}

}  // namespace nightcap::ui
