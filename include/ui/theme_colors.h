// Added by NightcapBrothers.
#ifndef NIGHTCAP_UI_THEME_COLORS_H_
#define NIGHTCAP_UI_THEME_COLORS_H_

#include <optional>
#include <string>
#include <string_view>

namespace nightcap::ui {

// The two colours the user picks. No GTK here, so the in-game menu shares it.
inline constexpr std::string_view kMainColorKey = "launcher.main_color";
inline constexpr std::string_view kSecondColorKey = "launcher.second_color";
inline constexpr std::string_view kDefaultMainColor = "#6200ea";
inline constexpr std::string_view kDefaultSecondColor = "#00c853";

struct Rgb {
  double r = 0;
  double g = 0;
  double b = 0;
};

// Reads "#rrggbb"; nothing for any other text.
std::optional<Rgb> ParseColor(std::string_view text);
std::string ColorText(const Rgb& color);

// `amount` 0 is `from`, 1 is `to`.
Rgb Mix(const Rgb& from, const Rgb& to, double amount);
// White or near black, whichever reads better on `fill`.
Rgb InkOn(const Rgb& fill);
// `color`, made lighter only as far as text on a dark panel needs.
Rgb OnDark(const Rgb& color);

struct ThemeColors {
  Rgb main;
  Rgb second;
};

// Text that is no colour, empty included, gives the default.
ThemeColors ThemeFrom(std::string_view main, std::string_view second);

// Style for the launcher, its own fills `opacity_percent` solid.
std::string ThemeCss(const ThemeColors& theme, int opacity_percent);

}  // namespace nightcap::ui

#endif  // NIGHTCAP_UI_THEME_COLORS_H_
