// Added by NightcapBrothers.
#include "window/fill_screen.h"

#include <SDL3/SDL.h>
#include <fcntl.h>
#include <spawn.h>
#include <unistd.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

extern char** environ;

namespace mocktail::window {
namespace {

// One "OUTPUT WIDTHxHEIGHT" line per screen in use.
#define NIGHTCAP_SCREEN_MODES \
  "xrandr --current 2>/dev/null | awk '/ connected/{o=$1} /\\*/{print o, $1}'"

// SDL puts the screen back on a normal exit, but X11 keeps the small mode when
// the game is killed. This helper outlives the game, sees its end of the pipe
// close, and puts back any screen that is still changed.
bool StartScreenGuard() {
  static bool started = false;
  if (started) return true;
  std::string before;
  if (FILE* modes = popen(NIGHTCAP_SCREEN_MODES, "re")) {
    char line[256];
    while (std::fgets(line, sizeof line, modes) != nullptr) before += line;
    pclose(modes);
  }
  if (before.empty()) return false;
  int ends[2];
  if (pipe2(ends, O_CLOEXEC) != 0) return false;
  static const char kScript[] =
      "read -r _; sleep 1; [ \"$(" NIGHTCAP_SCREEN_MODES ")\" = \"$1\" ] || "
      "printf '%s\\n' \"$1\" | while read -r output mode; do "
      "xrandr --output \"$output\" --mode \"$mode\"; done";
  while (!before.empty() && before.back() == '\n') before.pop_back();
  char* const arguments[] = {const_cast<char*>("sh"), const_cast<char*>("-c"),
                             const_cast<char*>(kScript),
                             const_cast<char*>("nightcap-screen-guard"),
                             before.data(), nullptr};
  posix_spawn_file_actions_t actions;
  posix_spawn_file_actions_init(&actions);
  posix_spawn_file_actions_adddup2(&actions, ends[0], STDIN_FILENO);
  posix_spawnattr_t attributes;
  posix_spawnattr_init(&attributes);
  // Its own session, so a signal to the game's group does not reach it.
  posix_spawnattr_setflags(&attributes, POSIX_SPAWN_SETSID);
  pid_t child = 0;
  const int failed = posix_spawn(&child, "/bin/sh", &actions, &attributes,
                                 arguments, environ);
  posix_spawnattr_destroy(&attributes);
  posix_spawn_file_actions_destroy(&actions);
  close(ends[0]);
  if (failed != 0) {
    close(ends[1]);
    return false;
  }
  // The write end stays open for as long as this process lives.
  started = true;
  return true;
}

}  // namespace

bool FillScreenEnabled() {
  const char* value = std::getenv("NIGHTCAP_FILL_SCREEN");
  return value != nullptr && std::strcmp(value, "1") == 0;
}

bool FillScreen(SDL_Window* window, int width, int height) {
  SDL_DisplayMode mode;
  if (!SDL_GetClosestFullscreenDisplayMode(SDL_GetDisplayForWindow(window),
                                           width, height, 0.0F, false, &mode)) {
    std::fprintf(stderr, "  [fill-screen] no screen mode for %dx%d: %s\n",
                 width, height, SDL_GetError());
    return false;
  }
  const char* driver = SDL_GetCurrentVideoDriver();
  if (driver != nullptr && std::strcmp(driver, "x11") == 0 &&
      !StartScreenGuard()) {
    std::fprintf(stderr,
                 "  [fill-screen] off: xrandr is needed to put the screen back "
                 "after a crash\n");
    return false;
  }
  if (!SDL_SetWindowFullscreenMode(window, &mode) ||
      !SDL_SetWindowFullscreen(window, true)) {
    std::fprintf(stderr, "  [fill-screen] refused: %s\n", SDL_GetError());
    return false;
  }
  std::fprintf(stderr, "  [fill-screen] screen mode %dx%d for %dx%d\n", mode.w,
               mode.h, width, height);
  return true;
}

}  // namespace mocktail::window
