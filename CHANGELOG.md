# Changelog

What the modern build changes from the retail game: _Contract J.A.C.K._
(Europe), version 1.1.

The legacy build is the retail game rebuilt from source, unchanged, bugs
included; none of this applies to it. [`docs/MODERN.md`](docs/MODERN.md)
covers each change in detail, under its item number (EN-30, CL-40 and so
on). [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md) describes the retail
bugs. [`docs/VARIABLES.md`](docs/VARIABLES.md) lists the console variables.

## Unreleased

Since the `nightly` release of 2026-10:

- **Internet play through 333networks.** Public servers are on the server
  list of 333networks (333networks.com), and the join screen shows that
  list. GameSpy's servers are gone. Forward UDP port 27888 to host. (GS-2,
  GS-3)
- **A developer console.** The key to the left of `1`, or Shift+Esc,
  opens the engine's console over the game. Single player pauses while it
  is open. New commands `GetPos` and `SetPos`. (EN-10, CL-10)
- **A field-of-view slider** on the Display screen: 50 to 100 degrees
  vertical (78 in retail). The horizontal angle keeps retail's shape, and
  a wide screen widens it. The change applies at once. (CL-36)
- **Antialiasing** on the Display screen: off, 2x, 4x or 8x, full screen
  or in a window (`AntiAliasFSOverSample`). The renderer starts again
  when you change it. (EN-35)
- **Anisotropic filtering at 2x, 4x, 8x or 16x** on the Performance
  screen. Retail's "On" gave a degree of 1, which is no better than
  bilinear filtering. (CL-37)
- **Settings in a file beside the game.** The launcher, the game and the
  dedicated server keep their settings in `settings.ini` in the game
  directory, not in the registry. A Wine or Proton prefix can change, and
  the settings stay. The values that an earlier modern build wrote to the
  registry are read once more when the file does not have them. Nothing
  is written to the registry. (APPS-9)
- **The 4:3 cinematics setting is now `RestrictCinematicsTo4x3`**, as in
  nolfsrc. A config that has the old `Cinematics43` loses the setting:
  set it again on the Display screen. (CL-35)
- **The Display screen's settings stay for the next start.** The field
  of view, antialiasing, the frame rate limit and the 4:3 cinematics
  setting are now kept in `display.cfg`. Before, the frame rate limit
  and the 4:3 cinematics setting were lost when the game stopped.
  (CL-36)
- **A crafted player name or chat line can no longer crash a client or a
  server** (CVE-2004-1500). The error logs write text, and long chat lines
  fit their buffers. (EN-63)
- **The launcher waits for the game.** It stays open while the game runs,
  so Steam's overlay and Remote Play keep working. (APPS-51)
- **The installers have `--prepare` and `--verify`.** Without disc
  images, copy the retail files from an installed game, then run the
  installer with `--prepare` and `--verify` (`docs/INSTALL.md`, "Manual
  install"). `RETAIL.sha256` lists the files from the discs; `SHA256SUMS`
  lists only the files of the archive.
- **The cheats `gimmemod` and `gimmegear`** each do what their name says,
  and the chase-view cheat works in single player. (CL-52, CL-53)

## The modern build, compared with retail

### Graphics and display

- **Wide screens.** The game and the launcher offer every resolution at
  least as wide as 4:3. The field of view widens with the screen (Hor+)
  instead of stretching. (EN-30, CL-31, APPS-30)
- **Menus and the HUD at any resolution.** The menus keep their 4:3
  layout in the centre, and the HUD keeps to the screen's edges. Scopes,
  camera overlays and damage flashes fill a wide screen. (CL-30, CL-33,
  CL-47, CL-51, EN-33, EN-34)
- **A field-of-view slider, antialiasing and anisotropic filtering up to
  16x.** (CL-36, EN-35, CL-37)
- **Window mode:** full screen, a window, or a borderless window at the
  desktop's resolution, on the Display screen and in the launcher. A
  window can be any size. A fresh install starts in a window that fits
  the desktop (full screen on a Steam Deck). (EN-2, EN-31, EN-32, CL-32,
  APPS-31, APPS-32)
- **4:3 cinematics:** an option puts black bars beside the cutscenes on a
  wide screen. (CL-35)
- **The zoomed view keeps its shape.** (CL-34)
- **A developer console**, which retail kept but never showed. (EN-10,
  CL-10)

### Frame rate and timing

- **A frame-rate limit:** 240 frames a second by default; the Display
  screen offers 60, 120, 144, 240 or none. Multiplayer stays at 60 at
  most. (EN-40, CL-40)
- **The game behaves the same at high frame rates.** In retail, the AIs
  slowed down, the player ran and crouched slower and jumped higher,
  vehicles were slower, particle systems stopped, aim, sparks and debris
  changed, the player rose lower out of water, and the music's moods
  dropped out. (EN-41, CL-41 to CL-45, GAME-40)
- **V-sync in a window** caps the frame rate instead of halving it, and
  V-sync off works in a window under Wine. (EN-43, EN-62)
- **A frame-rate counter** (`ShowFramerate 1`) and a frame-time log
  (`FrameTimeLog`). (CL-46, EN-42)

### Controller

- **Xbox-style controllers through XInput**, with analog look and
  movement, a default layout, menus, cutscenes and decisions with the
  controller, and a Controller screen. DirectInput joysticks are gone.
  (EN-20 to EN-22, CL-20 to CL-24)

### Sound and movies

- **The movies play** on our Bink player, built on FFmpeg; no RAD binary
  ships. (X-1)
- **The speech plays with no codec installed:** `SndDrv.dll` decodes its
  MP3 itself. (EN-50)

### Multiplayer

- **Internet play through 333networks.** Public servers are on the server
  list of 333networks (333networks.com), and the join screen shows that
  list. GameSpy's servers are gone. Forward UDP port 27888 to host. (GS-2,
  GS-3)
- **No CD key.** The server no longer asks clients for a key that
  GameSpy's dead servers cannot check. (APPS-6)

### Launcher and installation

- **No disc.** The launcher no longer looks for the disc, and plays the
  game in its own directory without the installer's registry values.
  (APPS-4, APPS-5, APPS-8)
- **Settings in a file beside the game**, not in the registry.
  (APPS-7, APPS-9)
- **The launcher waits for the game.** (APPS-51)
- **The run script** plays the movies and needs no codec. (APPS-50)

### Bug fixes

The modern build fixes the retail bugs that `docs/RETAIL_BUGS.md` lists
under "Fixed so far": among them crashes in the music manager, the sound
system, the join screen and the message queue, handle leaks in GameSpy and
the launcher, and the cheats' names. (GS-1, GAME-1 to GAME-5, EN-1,
EN-3 to EN-8, EN-60, EN-61, APPS-1 to APPS-3, CL-50 and others)
