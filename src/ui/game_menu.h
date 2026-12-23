// Added by NightcapBrothers.
#ifndef NIGHTCAP_UI_GAME_MENU_H_
#define NIGHTCAP_UI_GAME_MENU_H_

#include <filesystem>

namespace nightcap::ui {

// The menu F8 opens over the game. It edits the same config.yaml as the
// launcher; overlay rows apply at once, the others at the next start, and the
// menu says which is which. It never touches Roblox: it draws its own layer
// and keeps the keys and clicks meant for it.
void InstallGameMenu(const std::filesystem::path& config_file);

}  // namespace nightcap::ui

#endif  // NIGHTCAP_UI_GAME_MENU_H_
