// Added by NightcapBrothers.
#ifndef MOCKTAIL_WINDOW_HOST_EVENT_HOOK_H_
#define MOCKTAIL_WINDOW_HOST_EVENT_HOOK_H_

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_video.h>

namespace mocktail::window {

// Sees each event of the game window on the SDL thread before Roblox does.
// True keeps the event from Roblox.
using HostEventHook = bool (*)(const SDL_Event& event, SDL_Window* window);

// Set before Init(); null for none.
void SetHostEventHook(HostEventHook hook);

}  // namespace mocktail::window

#endif  // MOCKTAIL_WINDOW_HOST_EVENT_HOOK_H_
