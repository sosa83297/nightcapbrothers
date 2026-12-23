// Added by NightcapBrothers.
#include "ui/translate.h"

#include <cstdio>
#include <cstdlib>
#include <optional>
#include <unordered_map>
#include <utility>
#include <vector>

#include "ui/settings_model.h"

namespace nightcap::ui {
namespace {

bool g_portuguese = false;

// Parts inside parts: a list of sentences, each with a name in it.
constexpr int kMaximumDepth = 12;

std::string Translate(std::string_view text, int depth);

const std::unordered_map<std::string_view, std::string_view>& Exact() {
  static const auto* table = [] {
    auto* built = new std::unordered_map<std::string_view, std::string_view>;
    for (std::size_t index = 0; index < kPortugueseCount; ++index) {
      built->emplace(kPortuguese[index].english, kPortuguese[index].translated);
    }
    return built;
  }();
  return *table;
}

// The parts of `text` that stand where `pattern` has "{}".
std::optional<std::vector<std::string_view>> Match(std::string_view pattern,
                                                   std::string_view text) {
  std::vector<std::string_view> parts;
  std::size_t hole = pattern.find("{}");
  if (text.substr(0, hole) != pattern.substr(0, hole)) return std::nullopt;
  text.remove_prefix(hole);
  while (hole != std::string_view::npos) {
    pattern.remove_prefix(hole + 2);
    hole = pattern.find("{}");
    const std::string_view next = pattern.substr(0, hole);
    std::size_t end = 0;
    if (hole == std::string_view::npos) {
      if (text.size() < next.size() ||
          text.substr(text.size() - next.size()) != next) {
        return std::nullopt;
      }
      end = text.size() - next.size();
    } else {
      end = text.find(next);
      if (end == std::string_view::npos) return std::nullopt;
    }
    if (end == 0) return std::nullopt;
    parts.push_back(text.substr(0, end));
    text.remove_prefix(end + next.size());
  }
  return parts;
}

std::string Fill(std::string_view pattern,
                 const std::vector<std::string_view>& parts, int depth) {
  std::string filled;
  for (const std::string_view part : parts) {
    const std::size_t hole = pattern.find("{}");
    filled += pattern.substr(0, hole);
    filled += Translate(part, depth);
    pattern.remove_prefix(hole + 2);
  }
  return filled.append(pattern);
}

std::string Replace(std::string text, std::string_view from,
                    std::string_view to) {
  for (std::size_t at = 0; (at = text.find(from, at)) != std::string::npos;
       at += to.size()) {
    text.replace(at, from.size(), to);
  }
  return text;
}

constexpr std::pair<std::string_view, std::string_view> kMarkup[] = {
    {"&lt;", "<"}, {"&gt;", ">"},    {"&quot;", "\""},
    {"&#39;", "'"}, {"&apos;", "'"}, {"&amp;", "&"}};

std::string Translate(std::string_view text, int depth) {
  if (text.empty() || depth > kMaximumDepth) return std::string(text);
  if (const auto found = Exact().find(text); found != Exact().end()) {
    return std::string(found->second);
  }
  // Sentences and facts put together at run time.
  for (const std::string_view joint : {"\n\n", " · "}) {
    const std::size_t at = text.find(joint);
    if (at == std::string_view::npos) continue;
    const std::string_view first = text.substr(0, at);
    const std::string_view rest = text.substr(at + joint.size());
    // The whole may be one pattern, so its parts must both be known.
    std::string left = Translate(first, depth + 1);
    std::string right = Translate(rest, depth + 1);
    if (left != first || right != rest) {
      return left.append(joint).append(right);
    }
  }
  for (std::size_t index = 0; index < kPortuguesePatternCount; ++index) {
    const Translation& pattern = kPortuguesePatterns[index];
    if (const auto parts = Match(pattern.english, text)) {
      return Fill(pattern.translated, *parts, depth + 1);
    }
  }
  // Text already escaped for Pango markup.
  if (text.find('&') != std::string_view::npos) {
    std::string plain(text);
    for (const auto& [escaped, character] : kMarkup) {
      plain = Replace(plain, escaped, character);
    }
    if (plain != text) {
      std::string translated = Translate(plain, depth + 1);
      if (translated != plain) {
        translated = Replace(translated, "&", "&amp;");
        translated = Replace(translated, "<", "&lt;");
        return Replace(translated, ">", "&gt;");
      }
    }
  }
  static const bool log = std::getenv("NIGHTCAP_LOG_UNTRANSLATED") != nullptr;
  if (log && depth == 0) {
    std::fprintf(stderr, "  [untranslated] %.*s\n",
                 static_cast<int>(text.size()), text.data());
  }
  return std::string(text);
}

}  // namespace

void SetLanguage(std::string_view language) {
  g_portuguese = language == "pt_BR";
}

void SetLanguageFromEnvironment() {
  const char* language = std::getenv(kLanguageVariable);
  SetLanguage(language != nullptr ? language : "");
}

void ExportLanguage(const std::filesystem::path& config_file) {
  mocktail::ui::SettingsDocument document(config_file);
  std::string error;
  const std::string language =
      document.Load(&error) ? document.Value(kLanguageKey) : std::string();
  setenv(kLanguageVariable, language.empty() ? "en" : language.c_str(), 1);
}

std::string Tr(std::string_view text) {
  return g_portuguese ? Translate(text, 0) : std::string(text);
}

}  // namespace nightcap::ui
