// Added by NightcapBrothers.
#include "ui/problem_report.h"

#include <pwd.h>
#include <sys/utsname.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <thread>

#include "runtime/failure_reason.h"
#include "ui/translate.h"

namespace nightcap::ui {
namespace {

using mocktail::ui::Setting;
using mocktail::ui::SettingKind;

std::string Environment(const char* name) {
  const char* value = std::getenv(name);
  return value == nullptr ? "" : value;
}

// The text after `name` and `separator` on the first line that starts with
// `name`, without spaces and quotes around it.
std::string FieldOf(const char* file, std::string_view name, char separator) {
  std::ifstream input(file);
  for (std::string line; std::getline(input, line);) {
    if (line.compare(0, name.size(), name) != 0) continue;
    const std::size_t at = line.find(separator);
    if (at == std::string::npos) continue;
    const std::size_t begin = line.find_first_not_of(" \t\"", at + 1);
    const std::size_t end = line.find_last_not_of(" \t\"");
    if (begin == std::string::npos || end < begin) return {};
    return line.substr(begin, end - begin + 1);
  }
  return {};
}

std::string GraphicsDrivers() {
  std::string drivers;
  for (int card = 0; card < 8; ++card) {
    std::error_code error;
    const std::filesystem::path driver = std::filesystem::read_symlink(
        "/sys/class/drm/card" + std::to_string(card) + "/device/driver", error);
    if (error) continue;
    if (!drivers.empty()) drivers += ", ";
    drivers += driver.filename().string();
  }
  return drivers;
}

bool IsWord(char letter) {
  const auto byte = static_cast<unsigned char>(letter);
  return std::isalnum(byte) || letter == '_' || letter == '-' || byte >= 0x80;
}

// With `whole_word`, "ana" is left alone inside "banana".
void ReplaceAll(std::string* text, std::string_view from, std::string_view to,
                bool whole_word) {
  if (from.empty()) return;
  for (std::size_t at = text->find(from); at != std::string::npos;
       at = text->find(from, at)) {
    const std::size_t end = at + from.size();
    if (whole_word && ((at > 0 && IsWord((*text)[at - 1])) ||
                       (end < text->size() && IsWord((*text)[end])))) {
      at = end;
      continue;
    }
    text->replace(at, from.size(), to);
    at += to.size();
  }
}

std::string Lower(std::string_view text) {
  std::string lower(text);
  std::transform(lower.begin(), lower.end(), lower.begin(),
                 [](unsigned char letter) {
                   return static_cast<char>(std::tolower(letter));
                 });
  return lower;
}

bool AboutSignIn(std::string_view line) {
  constexpr std::array<std::string_view, 7> kMarks = {
      "roblosecurity", "authorization", "ticket", "cookie",
      "password",      "token",         "secret"};
  const std::string lower = Lower(line);
  return std::any_of(kMarks.begin(), kMarks.end(), [&](std::string_view mark) {
    return lower.find(mark) != std::string::npos;
  });
}

std::string ScrubWord(std::string_view word) {
  if (word.find("://") != std::string_view::npos ||
      word.find('@') != std::string_view::npos) {
    return "[...]";
  }
  std::string out;
  for (std::size_t at = 0; at < word.size();) {
    if (!std::isalnum(static_cast<unsigned char>(word[at]))) {
      out += word[at++];
      continue;
    }
    std::size_t end = at;
    std::size_t digits = 0;
    std::size_t most_digits = 0;
    while (end < word.size() &&
           std::isalnum(static_cast<unsigned char>(word[end]))) {
      digits = std::isdigit(static_cast<unsigned char>(word[end])) ? digits + 1
                                                                   : 0;
      most_digits = std::max(most_digits, digits);
      ++end;
    }
    if (most_digits >= 6 || end - at >= 32) {
      out += "[...]";
    } else {
      out += word.substr(at, end - at);
    }
    at = end;
  }
  return out;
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

std::string Shown(const Setting& setting, const std::string& value) {
  if (setting.kind == SettingKind::kToggle) {
    return Tr(mocktail::ui::ToggleState(setting, value) ? "On" : "Off");
  }
  const std::size_t index = mocktail::ui::ChoiceIndex(setting, value);
  return index == mocktail::ui::kNoChoice ? value
                                          : Tr(setting.choices[index].label);
}

// Roblox writes the card's name as it starts.
std::string GraphicsCard(std::string_view log) {
  constexpr std::string_view kBefore = "Checking GPU ";
  const std::size_t at = log.find(kBefore);
  if (at == std::string_view::npos) return {};
  const std::size_t begin = at + kBefore.size();
  const std::size_t end = log.find(" against", begin);
  if (end == std::string_view::npos || end - begin > 120) return {};
  const std::string_view name = log.substr(begin, end - begin);
  return name.find('\n') == std::string_view::npos ? std::string(name) : "";
}

}  // namespace

SystemFacts ReadSystemFacts() {
  SystemFacts facts;
  facts.system = FieldOf("/etc/os-release", "PRETTY_NAME", '=');
  utsname kernel{};
  if (uname(&kernel) == 0) {
    facts.kernel = std::string(kernel.release) + " " + kernel.machine;
    facts.host = kernel.nodename;
  }
  facts.desktop = Environment("XDG_CURRENT_DESKTOP");
  const std::string session = Environment("XDG_SESSION_TYPE");
  if (!session.empty()) {
    facts.desktop += (facts.desktop.empty() ? "" : ", ") + session;
  }
  facts.processor = FieldOf("/proc/cpuinfo", "model name", ':');
  if (const unsigned threads = std::thread::hardware_concurrency();
      threads != 0 && !facts.processor.empty()) {
    facts.processor += " (x" + std::to_string(threads) + ")";
  }
  const double kilobytes =
      std::strtod(FieldOf("/proc/meminfo", "MemTotal", ':').c_str(), nullptr);
  if (kilobytes > 0) {
    char text[32];
    std::snprintf(text, sizeof(text), "%d MB",
                  static_cast<int>(kilobytes / 1024));
    facts.memory = text;
  }
  facts.graphics_driver = GraphicsDrivers();
  facts.home = Environment("HOME");
  if (const passwd* account = getpwuid(getuid()); account != nullptr) {
    facts.user = account->pw_name;
  }
  return facts;
}

std::string ScrubPrivate(std::string_view text, const SystemFacts& facts) {
  std::string out;
  for (std::size_t begin = 0; begin < text.size();) {
    const std::size_t end = std::min(text.find('\n', begin), text.size());
    std::string line(text.substr(begin, end - begin));
    begin = end + 1;
    if (AboutSignIn(line)) continue;
    if (facts.home.size() > 1) ReplaceAll(&line, facts.home, "~", false);
    ReplaceAll(&line, facts.user, "[...]", true);
    ReplaceAll(&line, facts.host, "[...]", true);
    if (!out.empty()) out += '\n';
    for (std::size_t at = 0; at < line.size();) {
      const std::size_t space = std::min(line.find(' ', at), line.size());
      out += ScrubWord(std::string_view(line).substr(at, space - at));
      if (space < line.size()) out += ' ';
      at = space + 1;
    }
  }
  return out;
}

std::string ProblemReport(const mocktail::ui::SettingsDocument& document,
                          const std::filesystem::path& fflags,
                          std::string_view version,
                          std::string_view roblox_version, std::string_view log,
                          const SystemFacts& facts) {
  std::string text;
  const auto add = [&text](std::string_view label, std::string_view value) {
    if (value.empty()) return;
    text += "- " + Tr(label) + ": " + std::string(value) + "\n";
  };
  add("NightcapBrothers", version);
  add("Roblox", roblox_version);
  text += "\n" + Tr("Computer") + "\n";
  add("System", facts.system);
  add("Kernel", facts.kernel);
  add("Desktop", facts.desktop);
  add("Processor", facts.processor);
  add("Memory", facts.memory);
  add("Graphics card", ScrubPrivate(GraphicsCard(log), facts));
  add("Graphics driver", facts.graphics_driver);

  text += "\n" + Tr("Settings") + "\n";
  for (const std::string_view key :
       {"graphics_mode", "resolution", "window.fill_screen",
        "graphics.texture_detail", "graphics.backend", "graphics.vsync",
        "graphics.frame_rate_limit", "performance.gamemode",
        "performance.mangohud"}) {
    const Setting* setting = FindSetting(key);
    if (setting == nullptr) continue;
    std::string value;
    if (setting->kind == SettingKind::kGraphicsMode) {
      value = mocktail::ui::GraphicsMode(fflags);
    } else if (setting->kind == SettingKind::kResolution) {
      value = document.Resolution();
    } else {
      value = document.Value(key);
    }
    add(setting->title, Shown(*setting, value));
  }

  text += "\n" + Tr("Error the last time it ran") + "\n";
  const std::string reason =
      ScrubPrivate(mocktail::runtime::FailureReasonFromLog(log), facts);
  text += (reason.empty() ? Tr("None found") : reason) + "\n";
  return text;
}

}  // namespace nightcap::ui
