// Added by NightcapBrothers.
#ifndef NIGHTCAP_UI_TRANSLATE_H_
#define NIGHTCAP_UI_TRANSLATE_H_

#include <cstddef>
#include <filesystem>
#include <string>
#include <string_view>

namespace nightcap::ui {

inline constexpr std::string_view kLanguageKey = "launcher.language";
inline constexpr char kLanguageVariable[] = "NIGHTCAP_LANGUAGE";

struct Translation {
  std::string_view english;
  std::string_view translated;
};
extern const Translation kPortuguese[];
extern const std::size_t kPortugueseCount;
extern const Translation kPortuguesePatterns[];
extern const std::size_t kPortuguesePatternCount;

// "pt_BR" for Brazilian Portuguese; anything else is English.
void SetLanguage(std::string_view language);
// Uses the variable a parent process set.
void SetLanguageFromEnvironment();
// Puts the language saved in config.yaml in the variable, for the windows this
// process starts.
void ExportLanguage(const std::filesystem::path& config_file);

// `text` in the chosen language, or as it is when nothing translates it.
std::string Tr(std::string_view text);

}  // namespace nightcap::ui

#endif  // NIGHTCAP_UI_TRANSLATE_H_
