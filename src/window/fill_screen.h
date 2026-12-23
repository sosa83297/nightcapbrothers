// Added by NightcapBrothers.
#ifndef MOCKTAIL_WINDOW_FILL_SCREEN_H_
#define MOCKTAIL_WINDOW_FILL_SCREEN_H_

#include <SDL3/SDL_video.h>

namespace mocktail::window {

// window.fill_screen, exported by the config loader.
bool FillScreenEnabled();

// Puts `window` in fullscreen with the screen itself set to the mode closest
// to width x height, so the monitor stretches the picture and the GPU draws
// only the small one. False, with the window left as it is, when it cannot.
bool FillScreen(SDL_Window* window, int width, int height);

}  // namespace mocktail::window

#endif  // MOCKTAIL_WINDOW_FILL_SCREEN_H_
