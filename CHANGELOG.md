# Changelog

All the good stuff, newest first. ☕ Every version is on the [releases page](https://github.com/2B-4G10/Xbloom-Panel/releases).

## ☕ [4.20.002 · build 33](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.20.002-ds.33) · 2026-12-04

- MAINTENANCE_TOKEN dropped: back to the built-in token everywhere; Dependabot PRs it can't merge stay open with a notice instead of failing
- Hold ESP32 platform at 55.03.39: 61.04.00 doesn't build yet
- Check MAINTENANCE_TOKEN before using it: a rejected token now warns and falls back to the built-in one instead of failing the release, the platform check and Dependabot merges
- CI: skip builds on drafts; time limits for the quick jobs (#14)
- Publish releases with MAINTENANCE_TOKEN when it is set (#13)
- Maintenance token for Dependabot merges and platform bumps (merges workflow changes, starts the checks); storage cleanup removed (public repo: Actions storage is free)
- Catch AI-tool branch names in the AI traces check (#12)
- Add Arabic and Chinese READMEs (#11)
- Check every change for AI traces and secrets
- Storage cleanup: run every other day instead of daily
- Storage cleanup: keep 1 day of artifacts instead of 3
- Prune old artifacts and dead caches every night
- Build tools: cryptography >=50 (fixes PYSEC-2026-3552/3553/3554, GHSA-537c-gmf6-5ccf); ecdsa's PYSEC-2026-1325 reviewed (no fix; the build doesn't sign with ecdsa)
- Build tools: keep pioarduino 6.1.19 (6.2.0 breaks the build: SCons mismatch), install starlette >=1.3.1 over it (fixes PYSEC-2026-161/248/249/2280/2281; only pio home uses it)
- Build tools: pioarduino 6.2.0.post1 (starlette >=1.3.1, fixes PYSEC-2026-161/248/249/2280/2281); always upgrade to the newest allowed versions; pip-audit on every build; platform bumps keep the newest core
- Changelog for v4.20.001-ds.24 [skip ci]


## ☕ [4.20.001 · build 24](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.20.001-ds.24) · 2026-11-26

### ✨ New
- ☀️ **Brightness.** A slider in **Settings → Screen**. It dims the picture, not the backlight, so it stays silent.
- 🎁 **What's new.** After an update, the panel shows a short list of what changed, once.
- ⏱️ **Auto-start timer on the Scale.** Tap **Auto**, then pour: the stopwatch starts with the first gram, and shows your pour rate in g/s.
- 🧯 **Crash reports, only if you agree.** If the panel ever restarts after a problem, it asks before sending a short technical report (version and where it stopped, nothing personal), so it can be fixed fast.

### 🐞 Fixed
- 🌡️ **Brewer water up to 99 °C.** The dial stopped at 96. Every degree you pick is now sent as is.

### 🪄 Tidier
- 🕰️ **Idle clock** is one setting now: Off, White, Blue or Brown.


## ☕ [4.2.0 · build 23](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.2.0-ds.23) · 2026-11-26

- README: install once by cable, then updates over Wi-Fi; simpler
- Changelog for v4.2.0-ds.22 [skip ci]


## ☕ [4.2.0 · build 22](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.2.0-ds.22) · 2026-11-25

> [!TIP]
> **This is the last update you install by hand.** From now on the panel finds new versions by itself: **Settings → Software update → Install**. ✨

### ✨ New
- 🛜 **One-tap updates.** The panel checks GitHub for a new version after it joins Wi-Fi, and twice a day after that. **Settings** shows **Update ready** in green when one is out. Tap **Install**, and the panel downloads it, verifies it against the release's checksum and restarts into it. Your recipes and settings stay.
- 🔔 **A friendly pop-up when a new version is out.** Choose:
  - **Ok** to install it now.
  - **Cancel** to be asked again next time the panel starts.
  - **Remind me Tomorrow** to wait a day.
  - **Never Show This Again!** to see it only in Settings.
  - **Always Update Automatically** to let the panel update itself after two quiet minutes, never mid-brew.

  Change your mind anytime in **Software update → When an update is out**.
- 📱 Installing a file from your phone still works, as a backup, from the same screen.

### 🐞 Fixed
- 🔇 **No more buzzing in standby.** The backlight used to dim by flickering, which made its coil whine. Now it stays fully on and the picture itself is darkened, so standby is silent.
- 🇸🇦 **Arabic in the language menu** now shows with its letters joined and in the right order.

### 🔄 Updating
- **Last time by hand:** paste the README's one-line USB command, or upload the Wi-Fi update file from your phone. After that, updates are one tap on the panel.


## ☕ [4.1.3 · build 21](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.1.3-ds.21) · 2026-11-25

> [!IMPORTANT]
> **Fix release: opening a recipe no longer restarts the panel.** Please update.

### 🐞 Fixed
- ☕ **Opening any recipe restarted the panel.** The crash report pinned it down: the compiler kept a colour value among the program's instructions and read it in a way the ESP32-S3 doesn't allow there. The colours are now built a different way.
- 🛡️ **It can't slip back in:** every build now scans the whole firmware for that kind of read and refuses to publish if it finds one.

### 🔄 Updating
- **Panel restarting when you open a recipe?** Use **Settings → Software update** with the new Wi-Fi update file, or paste the README's one-line USB command.


## ☕ [4.1.2 · build 20](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.1.2-ds.20) · 2026-11-25

> [!NOTE]
> **Diagnostics release.** It helps track down a restart some panels have when opening a recipe.

### 🔧 Under the hood
- 🩺 **Crash reports that survive a restart:** if the panel ever crashes, it saves where, and prints it the next time it starts. It also prints why it last restarted: crash, watchdog, or a dip in USB power.
- 💻 **Watch the panel from the installer:** set `XBP_MONITOR=1` before the README command to see and save everything the panel prints, for example to report a problem.

### 🔄 Updating
Use the README's one-line USB command this time, so the panel also gets room for the crash reports. A Wi-Fi update works too, just without the saved crash reports.


## ☕ [4.1.1 · build 19](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.1.1-ds.19) · 2026-11-24

> [!IMPORTANT]
> **Fix release.** 4.0 and 4.1 could stop at start-up on a real panel, leaving a lit but blank screen. **4.1.1 fixes it.** Please update.

### 🐞 Fixed
- 🖥️ **Blank screen at start-up:** the panel's main program ran out of working memory (its stack) while drawing the first screen and restarted over and over. It now has three times the room, measured to leave plenty spare.

### 🛠️ Improved
#### 💻 One-command install: minutes, not an hour
- ⚡ **No building:** the command now downloads the ready-made firmware and Espressif's flashing tool. Nothing is compiled and nothing else is installed, so antivirus blocks and long builds are gone.
- 🚀 **Fastest safe speed:** it tries 921600, then 460800, then 115200 baud, whichever your cable handles. Flashing takes about a minute.
- ✅ **Checks its work:** every download is checksum-verified. After flashing it watches the panel start up and tells you if anything goes wrong, instead of just saying "Done".
- ⏭️ **Already up to date?** It notices in seconds and stops.
- 🔐 **Settings kept:** Wi-Fi and your xBloom sign-in stay. Use `XBP_FRESH=1` to start from scratch.
- 🧰 Building from source is still there for those who want it: `XBP_BUILD=1`.

### 🔄 Updating
- **Panel showing a blank screen?** Plug it in by USB and paste the README's one-line command. It installs 4.1.1 in a few minutes.
- **Otherwise:** use **Settings → Software update** as usual.


## ☕ [4.1.0 · build 18](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.1.0-ds.18) · 2026-11-23

> [!TIP]
> **Highlights:** 💻 an easier, faster one-command install on Windows and Mac · 🔄 same 4.1.0 panel firmware

### 🛠️ Improved
#### 💻 One-command install, smoother
- 🔑 **Signing in to GitHub is one step:** no more menus. It shows a code, you press Enter and approve it in the browser. If you're already signed in, this step is skipped.
- 💬 **Clear messages:** if your GitHub account hasn't been invited yet, it tells you so in red instead of failing silently.
- ⚡ **About 25 minutes faster:** the panel backup is now off by default. Want one anyway? Set `XBP_BACKUP=1` first (see the README).
- 🧹 **Picks up where it left off:** a half-finished earlier download no longer blocks the next try.

#### 📖 README
- 🖼️ The Double Shot logo now shows in the GitHub mobile app and in both light and dark themes.

### 🧪 Tested before release
- ✅ The README's install commands run as written on fresh Windows and Mac machines, with sign-in, download, every tool and the full firmware build all passing.
- ✅ The emulator walk-through of the panel still passes: 70 of 70 steps.

### 🔄 Updating
The panel firmware is the same as 4.1.0, so a panel that's already on 4.1.0 doesn't need this update. It's here for the easier install.


## ☕ [4.1.0 · build 17](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.1.0-ds.17) · 2026-11-23

> [!TIP]
> **Highlights:** 😋 colour emoji everywhere · ☕ five new starter recipes · 🧪 every release now tested in an emulator

### ✨ New
#### 😋 Emoji, everywhere
Every emoji shows in full colour, on every screen, just like on your phone:
- 😀 smileys and ❤️ hearts
- 👍🏽 skin tones and 👨‍👩‍👧‍👦 families
- 👩🏽‍💻 jobs, 1️⃣ keycaps and 🇸🇦 flags (4,012 in all)

Give a recipe an emoji name and the panel saves it exactly as you typed it.

#### ☕ Five new starter recipes
Under **Recipes → Starter**, next to Daily Pour Over, Light Roast and Dark Roast:

| | Recipe | Best for | Dose · Water |
|---|---|---|---|
| 🍓 | **Berry Bomb** | Fruity naturals: hot, fine, small pours to lift the berries | 15 g · 240 ml |
| 🍫 | **Chocolate Hug** | Chocolatey medium-dark beans: a round, heavy cup | 16 g · 240 ml |
| 🍯 | **Honey Morning** | Washed medium roasts: long bloom, slow middle pour | 15 g · 230 ml |
| 🧊 | **Iced Sunrise** | Iced pour over: brew strong onto about 120 g of ice | 20 g · 180 ml |
| 😋 | **Sweet Spot** | Any beans, any day: balanced 1:16 in four even pours | 15 g · 240 ml |

### 🐞 Fixed
- 🌐 **Arabic:** the temperature and pour pattern under each pour on the recipe page were cut off. They now show in full.

### 🧪 Tested before release
The real firmware now runs in an emulator on every change and taps through the whole panel:
- ✅ Start-up, Grinder, Brewer and Scale
- ✅ A full brew with pause and resume
- ✅ The recipe editor: an emoji name, then saving it
- ✅ Wi-Fi: a wrong password, then the right one
- ✅ Signing in, software update, the Double Shot page and the clock
- ✅ Restarts into Arabic and back to English

**70 of 70 steps passed.**

### 🔧 Under the hood
- 📦 Firmware is about 1.5 MB bigger (the emoji pictures). It still fits the update slot easily, so Wi-Fi updates work as before.


## ☕ [4.0.0 · build 16](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.0.0-ds.16) · 2026-11-23

> [!IMPORTANT]
> **A fresh start.** xBloom Panel by Double Shot is rebuilt from the ground up as Double Shot's own firmware. It's the same panel you know, now cleaner, faster to improve and ready for what's next.

### ✨ Everything the panel does
- ☕ **Your recipes:** Created and Shared, straight from your xBloom account. Load, start, pause and stop, with the dot-matrix brewing scene.
- ✏️ **Edit on the panel:** change or create recipes on the screen. Edits sync back to your account.
- ⚙️ **Grinder, Brewer and Scale:** the machine's manual modes, with drag-to-set controls, a timer and tare.
- 🌐 **English or العربية:** full Arabic with right-to-left screens.
- 🕰️ **Idle clock:** a dot-matrix clock instead of a dark screen, off at night if you like.
- 🛜 **Wi-Fi updates:** install new versions from your phone. A version that fails to start rolls back by itself.
- 🛍️ **Double Shot tab:** the store page, with QR codes for the shop and WhatsApp.

### 🔄 Updating
Coming from 3.3.1? Use **Settings → Software update** as usual. Your Wi-Fi, xBloom sign-in and screen settings are kept.


## ☕ [3.3.1 · build 15](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v3.3.1-ds.15) · 2026-11-23

> [!TIP]
> **Highlight:** 🇸🇦 the panel now speaks **العربية**

### ✨ New
- 🌐 **Arabic language:** every screen translated, laid out right to left.
- 🔢 **Your choice of numbers** under **Settings → Language**:
  - **العربية · وحدات عربية:** Arabic numbers and units too (٨٠ مل, ٩٣°م)
  - **العربية · وحدات إنجليزية:** Arabic text, with numbers and units kept as 80 ml and 93°C
- 🔤 **Arabic fonts:** IBM Plex Sans Arabic, with letters joined properly.

### 🛠️ Improved
- 📏 **Whole names:** recipe names and labels always fit, with no more "…".
- 🧩 **No overlaps:** text and buttons rearrange so nothing collides, on every tab.

### 🔧 Under the hood
- 🗓️ Weekly automation, one job a day: watch the original project (Sun), dependency updates (Mon), platform check (Tue), release (Wed).


## ☕ [3.3.1 · build 12](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v3.3.1-ds.12) · 2026-11-21

> [!TIP]
> **Highlights:** 🛍️ the Double Shot tab · 📦 clearer download names

### ✨ New
- 🛍️ **Double Shot tab:** a full-screen store page with QR codes for the shop and WhatsApp.

### 🛠️ Improved
- 📦 **Clearer files:** each download is named after how you install it:
  - 🛜 `UPDATE-WiFi-or-USB` for the panel's update page
  - 🔌 `FULL-USB-ONLY` for a first install over USB
- 📖 **Simpler README:** what the panel does and how to install it, in a few steps.

### 🔧 Under the hood
- 🤖 Automatic releases, dependency updates and a watch on the original project.


## ☕ [3.3.1 · build 10](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v3.3.1-ds.10) · 2026-11-21

> [!TIP]
> **Highlight:** 🛍️ meet the new Double Shot tab

### ✨ New
- 🛍️ **Double Shot tab:** a full-screen store page with QR codes for the shop and WhatsApp, one tap from Home.

### 🔧 Under the hood
- 🔄 Build tools updated.


## ☕ [3.3.1 · build 7](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v3.3.1-ds.7) · 2026-11-21

> [!TIP]
> **Highlights:** 🖼️ Double Shot boot logo · 💻 one-command installers · 🧰 printable case

### ✨ New
- 🖼️ **Double Shot boot logo:** the panel starts with "By: DOUBLE SHOT".
- 💻 **One-command installers** for Mac and Windows: plug in the panel, paste one line, done.
- 🧰 **3D-printable case (STL)** and a link to the 90° USB-C cable.

### 📦 Based on xBloom Panel 3.3.1 by Mansour Alshekhi
- 🕰️ A steadier clock
- 🎛️ Drop-downs in Settings
- 🔄 A Sync button for your recipes

### 🔧 Under the hood
- 🤖 Automatic firmware builds and releases, and dependency updates.


## 🌱 Where it started

The original xBloom Panel by Mansour Alshekhi:
- **3.3.1**: a steadier clock, drop-downs in Settings and a Sync button
- **3.3.0**: the first firmware, a one-click installer and the case
