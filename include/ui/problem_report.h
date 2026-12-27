// Added by NightcapBrothers.
#ifndef NIGHTCAP_UI_PROBLEM_REPORT_H_
#define NIGHTCAP_UI_PROBLEM_REPORT_H_

#include <filesystem>
#include <string>
#include <string_view>

#include "ui/settings_model.h"

namespace nightcap::ui {

inline constexpr char kNewIssueUrl[] =
    "https://github.com/sosa83297/NightcapBrothers/issues/new"
    "?template=bug_report.yml";

// What a report says about the computer. Empty fields are left out.
struct SystemFacts {
  std::string system;
  std::string kernel;
  std::string desktop;
  std::string processor;
  std::string memory;
  std::string graphics_driver;
  // Never shown: ScrubPrivate takes these out of the error text.
  std::string home;
  std::string user;
  std::string host;
};

SystemFacts ReadSystemFacts();

// `text` without what could tell who the user is: the home folder, the user
// and computer names, links, e-mails, long numbers such as account ids, and
// long codes such as tokens. A line about a sign-in is dropped whole.
std::string ScrubPrivate(std::string_view text, const SystemFacts& facts);

// The text of a public bug report, in the window's language. Only the listed
// facts and settings go in, never the log itself: of the log, just the graphics
// card's name and the reason of a crash.
std::string ProblemReport(const mocktail::ui::SettingsDocument& document,
                          const std::filesystem::path& fflags,
                          std::string_view version,
                          std::string_view roblox_version, std::string_view log,
                          const SystemFacts& facts);

}  // namespace nightcap::ui

#endif  // NIGHTCAP_UI_PROBLEM_REPORT_H_
