// Added by NightcapBrothers.
#include "ui/theme_colors.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdio>

namespace nightcap::ui {
namespace {

constexpr Rgb kWhite{1, 1, 1};
constexpr Rgb kDark{0.06, 0.06, 0.08};

double Luminance(const Rgb& color) {
  const auto linear = [](double part) {
    return part <= 0.04045 ? part / 12.92
                           : std::pow((part + 0.055) / 1.055, 2.4);
  };
  return 0.2126 * linear(color.r) + 0.7152 * linear(color.g) +
         0.0722 * linear(color.b);
}

int Byte(double part) {
  return static_cast<int>(std::lround(std::clamp(part, 0.0, 1.0) * 255));
}

std::string Fill(const Rgb& color, int percent) {
  char text[48];
  // Whole numbers only: "%f" writes a comma in some languages, which CSS rejects.
  const int solid = std::clamp(percent, 0, 100);
  std::snprintf(text, sizeof text, "rgba(%d, %d, %d, %d.%02d)", Byte(color.r),
                Byte(color.g), Byte(color.b), solid / 100, solid % 100);
  return text;
}

}  // namespace

std::optional<Rgb> ParseColor(std::string_view text) {
  if (text.size() != 7 || text.front() != '#') return std::nullopt;
  unsigned value = 0;
  const char* end = text.data() + text.size();
  const auto read = std::from_chars(text.data() + 1, end, value, 16);
  if (read.ec != std::errc() || read.ptr != end) return std::nullopt;
  return Rgb{((value >> 16) & 0xFF) / 255.0, ((value >> 8) & 0xFF) / 255.0,
             (value & 0xFF) / 255.0};
}

std::string ColorText(const Rgb& color) {
  char text[16];
  std::snprintf(text, sizeof text, "#%02x%02x%02x", Byte(color.r),
                Byte(color.g), Byte(color.b));
  return text;
}

Rgb Mix(const Rgb& from, const Rgb& to, double amount) {
  return {from.r + (to.r - from.r) * amount, from.g + (to.g - from.g) * amount,
          from.b + (to.b - from.b) * amount};
}

Rgb InkOn(const Rgb& fill) {
  // Where black and white text have the same contrast.
  return Luminance(fill) > 0.18 ? kDark : kWhite;
}

Rgb OnDark(const Rgb& color) {
  Rgb light = color;
  for (int step = 0; step < 20 && Luminance(light) < 0.3; ++step) {
    light = Mix(light, kWhite, 0.1);
  }
  return light;
}

ThemeColors ThemeFrom(std::string_view main, std::string_view second) {
  return {ParseColor(main).value_or(*ParseColor(kDefaultMainColor)),
          ParseColor(second).value_or(*ParseColor(kDefaultSecondColor))};
}

std::string ThemeCss(const ThemeColors& theme, int opacity_percent) {
  const auto tinted = [&](double grey, double amount) {
    return Mix({grey, grey, grey + 0.015}, theme.main, amount);
  };
  const std::string window = Fill(tinted(0.035, 0.03), opacity_percent);
  const std::string sidebar = Fill(tinted(0.04, 0.10), opacity_percent);
  const std::string card = Fill(tinted(0.075, 0.08), opacity_percent);
  const std::string popover = ColorText(tinted(0.10, 0.08));
  const std::string dialog = ColorText(tinted(0.075, 0.08));
  const std::string main = ColorText(theme.main);
  const std::string main_ink = ColorText(InkOn(theme.main));
  const std::string second = ColorText(theme.second);
  const std::string second_ink = ColorText(InkOn(theme.second));
  return ":root { --accent-bg-color: " + main + "; --accent-fg-color: " +
         main_ink + "; --accent-color: " + ColorText(OnDark(theme.second)) +
         "; --window-bg-color: " + window + "; --view-bg-color: " + window +
         "; --headerbar-bg-color: " + window +
         "; --headerbar-backdrop-color: " + window +
         "; --sidebar-bg-color: " + sidebar +
         "; --sidebar-backdrop-color: " + sidebar + "; --card-bg-color: " +
         card + "; --popover-bg-color: " + popover + "; --dialog-bg-color: " +
         dialog +
         "; }\n"
         ".navigation-sidebar > row:selected, .version-pill.update { color: " +
         main_ink +
         "; }\n"
         "switch:checked { background-color: " +
         second +
         "; }\n"
         "button.launch-play { background-color: " +
         second + "; color: " + second_ink +
         "; }\n"
         "button.launch-play:hover { background-color: " +
         ColorText(Mix(theme.second, kWhite, 0.15)) +
         "; }\n"
         ".home-banner-fill { background-image: linear-gradient(to bottom, "
         "alpha(" +
         main + ", 0.35), alpha(" + second + ", 0.05) 75%); }\n";
}

}  // namespace nightcap::ui
