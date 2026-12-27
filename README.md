<!-- Modified by vii from komaruworld/mocktail. See "About this fork" below. -->
<!-- Modified by NightcapBrothers. -->
<div align="center">
  <img src="packaging/nightcapbrothers.png" alt="NightcapBrothers icon" width="128">
  <h1>NightcapBrothers</h1>
  <p><b>Roblox on Linux, made with modest PCs in mind.</b></p>
  <p>Made by two brothers from Brazil 🇧🇷</p>
  <p><a href="README.pt-BR.md">🇧🇷 Leia em português</a></p>
</div>

> [!IMPORTANT]
> NightcapBrothers is **not official**. It is not affiliated with, approved by or
> supported by Roblox Corporation. Roblox is not included: it is downloaded the
> first time you play.

## 💜 About this fork

NightcapBrothers is a mod of
**[Nightcap](https://github.com/CoderDayton/nightcap)**, by CoderDayton and
contributors. Nightcap came from
[Mocktail](https://github.com/komaruworld/mocktail), by komaruworld.

Making Roblox run on Linux is their work. Thank you! If you want the original
program, get it at <https://github.com/CoderDayton/nightcap>.

## ✨ What we changed

- 🥔 **Three graphics modes:** Potato (lightest), Balanced and Pretty (heaviest).
  "My settings" brings yours back.
- 📐 **Easy resolution switch:** from 320x240 to 1366x768, with an option to fill
  the screen.
- 🖼️ **Texture quality:** normal, low or very low. Needs Vulkan.
- 🎮 **A menu inside the game:** press **F8**. Some changes apply only after you
  reopen the game, and the menu says so.
- 📊 **More numbers on screen:** processor, memory and frame time.
- 🎨 **Purple and green look:** and you can pick both colors.
- 🌎 **Two languages:** English and Brazilian Portuguese.
- ↩️ **Back to default:** resets the settings but keeps your sign-in, language and
  colors.
- 🐞 **Report a problem:** writes a text about the error, which you read before
  copying.
- 🔔 **New version notice:** it only tells you. Nothing is installed by itself.
- 🧹 **Fewer menus:** we took the VR and Performance pages out of the settings.

Performance depends on your PC and on the game. Roblox does not let animations
and some particles be turned off.

## 📦 How to install on Linux Mint 27

We do not have a ready-made installer yet. For now, your PC builds the program.
You need internet, about 4 GB free and some patience: on modest PCs it takes a
while.

**1.** Open the **Terminal**.

**2.** Install what the build needs. It asks for your password:

```bash
sudo apt update
sudo apt install build-essential cmake git ninja-build pkg-config lld \
  libsdl3-dev libsdl3-ttf-dev libcurl4-openssl-dev libssl-dev \
  nlohmann-json3-dev libyaml-dev libpng-dev libelf-dev libminizip-dev \
  libcapstone-dev libgtk-4-dev libadwaita-1-dev libwebkitgtk-6.0-dev \
  libsecret-1-dev libutf8proc-dev libfontconfig1-dev libegl-dev \
  libvulkan-dev libplacebo-dev libavcodec-dev zlib1g-dev
```

**3.** Download NightcapBrothers:

```bash
git clone --recurse-submodules https://github.com/sosa83297/nightcapbrothers.git
cd nightcapbrothers
```

**4.** Build it. This is the slow part:

```bash
make build JOBS=2
```

**5.** Install it for your user:

```bash
make install PREFIX=$HOME/.local
```

**6.** Open **NightcapBrothers** from the Mint menu and click **Play**. If it is
not in the menu, log out of Mint and back in.

> [!TIP]
> Is the game slow? On the **Game** page, try the **Potato** mode. On the
> **Graphics** page, compare **Vulkan** and **OpenGL**: which one is faster
> changes from PC to PC.

## 🐞 Found a problem?

1. In NightcapBrothers, open the **About** page.
2. Under **Report a problem**, click **Report**.
3. Read the text and erase anything you do not want to show.
4. Click **Copy and open GitHub**.
5. Say what happened, paste the text with **Ctrl+V** and send it.

You need a GitHub account. If the program does not open, write straight to the
[Issues](https://github.com/sosa83297/NightcapBrothers/issues).

> [!WARNING]
> Issues are public. Never post your password, your sign-in or the program's full
> log.

## 📄 License

NightcapBrothers uses the [Apache License 2.0](LICENSE), the same as Nightcap and
Mocktail. The original authors' notices stay in the files, and parts from other
projects keep their own licenses.

"Roblox" is a trademark of Roblox Corporation.
