# Console variables

This file lists the console variables of Contract J.A.C.K.: what each
variable does, its default, and its menu setting. Commands and the methods
to run them are in [`CONSOLE.md`](CONSOLE.md). The changes of the modern
build are in [`MODERN.md`](MODERN.md).

This file does not list all the variables of the engine. It does not
include internal tuning values without a visible effect, and most debug
switches of the renderer.

The retail build has no console that a player can open. The modern build
has one: the key to the left of `1` opens it ([`MODERN.md`](MODERN.md),
EN-10). In both builds you set a variable on the command line, in
`autoexec.cfg`, or with the menus. The menus write the variables of their
settings.

## How variables work

- **Setting a variable.** Put `Name value` (or `"Name" "value"`) on a line
  of `autoexec.cfg`. On the command line, use `+Name value`. The launcher
  starts the engine with its command line in `launchcmds.txt`
  (`-cmdfile launchcmds.txt`). [`CONSOLE.md`](CONSOLE.md) gives the
  details.
- **Names are not case-sensitive.** `ScreenWidth` and `screenwidth` are the
  same variable.
- **Toggling.** The value `!` changes a variable between 0 and 1.
- **Config files.** The engine reads `autoexec.cfg` (or the file that
  `-config <file>` names), then `display.cfg` (or `-display <file>`),
  then the command line. Each one sets its values over the values before
  it.
- **What is saved.** The game does not write `autoexec.cfg`. The engine
  does not save it when the game stops (Lithtech.exe 0x40f880). Thus a
  value that you write in `autoexec.cfg` stays. The game saves the menu
  settings in two places:
  - `display.cfg`. The game writes it at start and each time it applies
    the display settings: `ScreenWidth`, `ScreenHeight`, `BitDepth`,
    `HardwareCursor`, `VSyncOnFlip`, `GammaR`, `GammaG`, `GammaB`. The
    modern build also writes `Windowed`, `WindowMode`,
    `RestrictCinematicsTo4x3`, `FovX`, `FovY`, `MaxFPS` and
    `AntiAliasFSOverSample` ([`MODERN.md`](MODERN.md), CL-32, CL-35,
    CL-36, CL-40, EN-35). Thus a resolution on the command line stays for
    the next start.
  - The player profile (see below).
- **The profile.** The game keeps many settings in the player profile,
  `Profiles\<name>.txt`. The retail build keeps the name of the current
  profile (`ProfileName`) in the registry, under
  `HKEY_LOCAL_MACHINE\SOFTWARE\Monolith Productions\Contract Jack\1.0`.
  The modern build keeps it in `settings.ini` in the game directory
  ([`MODERN.md`](MODERN.md), APPS-9). A new profile starts as a copy of
  `Profiles\default.prf`. The profile holds the key bindings, the mouse
  and keyboard settings, the game options, the crosshair, the sound
  settings, the Performance settings and the multiplayer setup. The
  profile loads after `autoexec.cfg`, `display.cfg` and the command line.
  Then it writes its values into their variables. Thus the profile
  replaces a value for these variables from `autoexec.cfg` or from the
  command line. Change them in the menus. The game saves the profile when
  you leave a menu screen. The tables show these variables as "profile",
  with the value of the shipped `default.prf`.
- **Restoring defaults.** The launcher's "Restore Defaults" option starts
  the game with `+RestoreDefaults 1`. The game loads the profile again from
  `default.prf`. The launcher also sets `HardwareCursor 1`, `VSyncOnFlip 1`
  and the three gamma values to 1.04.
- **Server variables.** The game server keeps its variables on its own
  console. Set them in `s_autoexec.cfg`. The server reads this file when it
  starts, but it does not write it.
- **Values for each level.** Each level sets `FarZ` and the fog variables
  (`FogEnable`, `FogNearZ`, `FogFarZ`, `SkyFogEnable` and others) when it
  loads. A value that you set for them stays only until the next level.
- **Console output.** Some variables write text to the console, which only
  the modern build shows. `ErrorLog 1` (in `autoexec.cfg` or on the command
  line) writes all the console text to `error.log`.

In the tables, "shipped" is the value in the shipped `autoexec.cfg` or
`default.prf`, when it is different from the default in the code.
"Modern" marks a different default or behaviour in the modern build.

## Modern build

These are the client's console variables that the modern build adds, and
the retail ones that it gives a new meaning or a menu. Each row gives the
`MODERN.md` item. `display.cfg` keeps the Display screen's settings (see
"What is saved" above); the controller's variables are not saved by the
game: set them in `autoexec.cfg` to keep them.

| Variable | Default | What it does |
|---|---|---|
| `MaxFPS` | 240 (retail: 0, and ignored in the final build) | The most frames a second; 0 is no limit; at most 1000. In multiplayer (hosting or joining) 60 at most. Display screen: "Frame rate limit" (60, 120, 144, 240, none). (EN-40, CL-40) |
| `ShowFramerate` | 0 | 1 shows the frame rate, averaged over 30 frames, at the top of the screen in play (the engine's `ShowFrameRate`, which only a debug engine shows). No menu. (CL-46) |
| `FrameTimeLog` | 0 | A number of milliseconds: every frame that takes at least that long goes to `frametime.log` (and the console) with what its time went on, and a summary every ten seconds; 0 is off. No menu. (EN-42) |
| `Windowed` | (engine) | 0 full screen, 1 a window (retail variable). The Display screen's and the launcher's "Window mode" now set it, and a change applies at once. Saved in `display.cfg` too. A fresh install gets the launcher's default: a window (full screen on a Steam Deck). (CL-32, APPS-31, APPS-32) |
| `WindowMode` | 0 | With `Windowed` 1: 1 a framed window, 2 a borderless window over the whole desktop at the desktop's resolution. 0 (a config from before the setting) is borderless only when the mode is as large as the desktop. Display: "Window mode". (EN-32, CL-32, APPS-31) |
| `FovY`, `FovX` | 78, 90 | The camera's vertical and horizontal angles, in degrees (retail variables). Display: "Field of view" sets `FovY` (50 to 100) and `FovX` with retail's shape (90 by 78). The modern build widens the horizontal angle further for a screen wider than 4:3. (CL-36, EN-30) |
| `AntiAliasFSOverSample` | 0 | Multisample antialiasing, samples for each pixel (retail renderer variable, now in a window too); fewer if the card has not that many. Read when the renderer starts. Display: "Anti-aliasing" (off, 2x, 4x, 8x; a change starts the renderer again). (EN-35) |
| `Anisotropic` | 0 | Anisotropic filtering, now as a degree: 0, 2, 4, 8 or 16 (held to the card's most). Performance screen: "Anisotropic filtering" (off, 2x, 4x, 8x, 16x). Retail's "On" wrote 1, no better than bilinear. (CL-37) |
| `ConsoleFont` | (none) | The console's TrueType face. If it is not set: the first installed face of Consolas, Lucida Console, Courier New, Liberation Mono, DejaVu Sans Mono and Courier. (EN-10) |
| `ConsoleFontSize` | 0 | The height of the console's letters in pixels (12 to 80); 0 is a 45th of the screen height. (EN-10) |
| `ConsoleEnable` | 1 | Retail variable. 0 now also keeps the console closed; its key is then a usual key. (EN-10) |
| `RestrictCinematicsTo4x3` | 0 | On a wide screen, 1 covers the sides beyond the centred 4:3 area while the cutscene letterbox is up. Display: "4:3 cinematics". `Cinematics43` before. (CL-35) |
| `PadLookSpeed` | 1 | Controller: the right stick's turn rate, times 180 degrees a second across and 120 up and down. Controller screen: "Look speed" (25-300%). (CL-20, CL-23) |
| `PadInvertY` | 0 | Controller: 1 makes the right stick's up look down. Controller screen: "Invert look". (CL-20, CL-23) |
| `PadLookCurve` | 2 | Controller: the right stick's response; its deflection past the dead zone is raised to this power (1 = linear; less than 1 is taken as 1). No menu. (CL-20) |
| `PadLookDeadZone` | 0.15 | Controller: the right stick's radial dead zone (0 to 0.9 of its travel). Controller screen: "Look dead zone" (0-50%). (CL-20, CL-23) |
| `PadMoveDeadZone` | 0.2 | Controller: the left stick's radial dead zone (0 to 0.9). Controller screen: "Move dead zone" (0-50%). (CL-20, CL-23) |
| `PadHoldButtons` | 0 | Set by the game, not a setting: the controller buttons (XInput's bits) that the game reads itself for the moment, which the bindings do not see. Never saved. (EN-20, CL-22) |

## Display and window

| Variable | Default | What it does |
|---|---|---|
| `ScreenWidth`, `ScreenHeight` | 640, 480 | The screen mode. Display: "Resolution". The launcher's Display dialog sends it. Saved in `display.cfg`. |
| `BitDepth` | 32 | The color depth of the screen. Saved in `display.cfg`. |
| `CardDesc` | (none) | The Direct3D device to use. The launcher sends it as `++CardDesc`. |
| `HardwareCursor` | 0 (shipped 1) | 1 uses the hardware cursor in the menus. `DisableHardwareCursor 1` (the launcher's "Disable Hardware Cursor") prevents it. Display: "Hardware cursor". |
| `VSyncOnFlip` | 1 | 1 waits for the refresh of the display. Display: "V Sync". |
| `GammaR`, `GammaG`, `GammaB` | 1, 1, 1 (shipped 1.04) | Gamma. Display: "Gamma" sets all three. |
| `FovX`, `FovY` | 90, 78 | The horizontal and vertical angles of the camera, in degrees. Retail: no menu. **Modern:** Display: "Field of view" sets `FovY` (50 to 100) and sets `FovX` to the retail shape ([`MODERN.md`](MODERN.md), CL-36). |
| `AntiAliasFSOverSample` | 0 | Multisample antialiasing, in samples for each pixel. The renderer reads it when it starts. Retail: no menu, and it does not work. **Modern:** Display: "Anti-aliasing" (off, 2x, 4x, 8x). It works in a window too. A change starts the renderer again ([`MODERN.md`](MODERN.md), EN-35). |
| `LockableBackBuffer` | 0 | 1 makes the back buffer lockable. The launcher's "Enable Screenshots" sets it. **Modern:** with antialiasing on, the back buffer is not lockable (EN-35). |
| `BackBufferCount` | 2 | Back buffers. 2 is triple buffering. Performance: "Triple buffering". The launcher's "Disable Triplebuffering" sets it to 1. |
| `ForceClear` | 0 (shipped 1) | 1 clears all the screen in each frame. |
| `LetterBox` | 0 | 1 shows the cinematic letterbox bars. |
| `ScreenFadeAtLevelStart` | 1 | 0 removes the fade-in at the start of a level. |
| `LoadScreenWait` | 1 | 0 goes into play after a load, without the screen that comes after the load ("Press any key", or the wait for the other players). |

## Performance and rendering

The game keeps the Performance settings in the profile (its sections
`[Settings]` and `[Details]`). When the profile loads, the game writes them
to these variables.

| Variable | Default | What it does |
|---|---|---|
| `PerformanceConfig` | (shipped `.CustomConfig`) | The preset of the Performance screen: `.DefaultLow`, `.DefaultMid`, `.DefaultHigh` or `.CustomConfig`. The names are about performance, not detail: `.DefaultLow` has the most detail. |
| `DetailLevel` | (shipped 2) | Texture resolution, 0 (low) to 2 (high). It sets `GroupOffset1` to `GroupOffset3`. Performance: "Texture resolution". |
| `MipMapOffset`, `GroupOffset0` to `GroupOffset3` | 0 | Skip the most detailed mipmap levels of all textures, or of one group. A higher value is less sharp. |
| `DynamicLightWorld` | 0 (shipped 1) | Dynamic lights on the world. Performance: "Dynamic lights". |
| `ShadowDetail` | (shipped 2) | Model shadows: 0 off, 1 low to 3 high. It sets `ModelShadow_Proj_Enable` and the blur, texture size, back-face culling and number of the projected shadows. Performance: "Shadows". |
| `BumpMapPolyGrids`, `FresnelPolyGrids` | 1, 1 | Bump mapping and the fresnel effect on water. Performance: "PolyGrid bump mapping", "PolyGrid fresnel". |
| `Anisotropic` | 0 (shipped 1) | Anisotropic filtering. The renderer reads the value as the degree. **Retail:** Performance: "Anisotropic filtering" (Off, On). "On" writes 1, which is not better than bilinear filtering. **Modern:** the menu has Off, 2x, 4x, 8x, 16x and writes 0, 2, 4, 8 or 16. The renderer limits it to the maximum of the card ([`MODERN.md`](MODERN.md), CL-37). |
| `Trilinear`, `Bilinear` | 0 (shipped 1), 1 | Texture filtering. Performance: "Trilinear filtering". |
| `EnvMapEnable` | 1 | Environment maps (chrome). Performance: "Environment map". |
| `DetailTextures` | 1 | Detail textures. Performance: "Detail textures". |
| `EnvironmentalDetail` | (shipped 3) | 0 off to 3 high. It sets the grass (`ScatterEnable`) and the snow (`SnowEnable`, `SnowDensityScale`). Performance: "Environmental". |
| `FXDetail` | (shipped 2) | 0 low to 2 high. It sets `ClientFXDetailLevel` and `DebrisFXLevel`. Performance: "Effects". |
| `Tracers`, `ShellCasings` | 1, 1 | Tracers and shell casings. Performance: "Tracers", "Shell casings". |
| `PreCacheAssets` | (shipped 1) | 1 tells the server to load the assets of a level before play. Performance: "Precache Assets". |
| `PerformanceLevel` | 1 (shipped 3) | The detail of some effects (particle trails, gibs, projectiles, water). |
| `32BitTextures`, `32BitLightMaps` | 0 (shipped 1), 1 | Keep textures and lightmaps at 32 bits, not 16 bits. |
| `MipMapBias` | 0 (shipped -1) | The mipmap bias. A lower value is sharper. |
| `Saturate` | 0 (shipped 1) | 1 doubles the brightness ramps ("saturated" lighting). |
| `LightMap`, `DynamicLight` | 1, 1 | Lightmaps; dynamic lights. |
| `MaxModelLights` | 4 | Dynamic lights for each model. |
| `MaxModelShadows` | 1 | Model shadows on or off. |
| `ModelLODOffset` | 0 | The level-of-detail bias of models. |
| `FarZ` | 10000 (shipped 100000) | The far clip distance. Each level sets its own value. |
| `FogEnable` | 0 | Distance fog. Each level sets it, and `FogNearZ`, `FogFarZ`, `FogR`, `FogG`, `FogB`. |
| `DrawSky` | 1 | 0 hides the sky. |
| `DrawWorld`, `DrawModels`, `DrawGuns`, `DrawSprites`, `DrawParticles`, `DrawPolyGrids`, `DrawLineSystems`, `DrawCanvases`, `DrawWorldModels`, `DrawVolumeEffects` | 1 | 0 hides each type of object. `DrawGuns` is the weapon in your hands. |
| `Wireframe` | 0 | 1 draws all as wireframe. |
| `LightmapsOnly`, `DrawFlat` | 0 | Debug views: lightmaps only; flat shading. |

## Sound and music

| Variable | Default | What it does |
|---|---|---|
| `SoundEnable`, `MusicEnable` | 1, 1 | Sound and music on or off. The launcher's "Disable Sound" and "Disable Music" send `DisableSound 1` and `DisableMusic 1` for one start. |
| `SoundVolume` | profile: 75 | Volume of the sound effects, 0 to 100. Sound: "Sound effects volume". |
| `SpeechSoundMultiplier` | 1 | Speech volume. Sound: "Speech volume". |
| `WeaponsSoundMultiplier`, `DefaultSoundMultiplier` | 1, 0.75 | Volume of the weapons and of the other sounds. No menu. |
| `MusicVolume` | profile: 950 | Music volume, -2500 (off) to 5000. Sound: "Music volume". |
| `MusicActive` | 1 | Music is playing. The game clears it when the music volume is at its minimum. |
| `Sound16Bit` | profile: 1 | Quality of the sound effects. Sound: "Sound effects quality". |
| `MusicQuality` | (performance) | Music quality. Sound: "Music quality". |
| `SoundFilters` | 0 (shipped 1) | Reverb and filters for each area. `DisableSoundFilters 1` (the launcher's "Disable Sound Filters") sets it to 0. |

## Mouse and keyboard

| Variable | Default | What it does |
|---|---|---|
| `MouseSensitivity` | profile: 2 | Mouse sensitivity, 0 to 10. Mouse: "Mouse sensitivity". |
| `MouseInvertY` | profile: 0 | 1 inverts the up and down movement of the mouse. Mouse: "Invert y axis". |
| `MouseLook` | profile: 1 | Mouse look. Mouse: "Always mouse look". |
| `InputRate` | profile: 12 | Smoothing of the mouse, 0 to 40. Mouse: "Mouse smoothing". |
| `AutoCenter` | profile: 0 | 1 centers the view when you stop to look up or down. Only without mouse look. Keyboard: "Auto-center". |
| `NormalTurnRate`, `FastTurnRate`, `LookUpRate` | profile: 1.5, 2.3, 2.5 | Turn and look speeds of the keyboard. Keyboard: "Normal turn speed", "Fast turn speed", "Up/down look speed". |
| `VehicleTurnRateScale` | profile: 1 | Steering speed of a vehicle. Mouse and Keyboard: "Vehicle turn speed". |
| `JoystickDisable` | 0 | 1 removes DirectInput joysticks. The launcher's "Disable Joysticks" sends `DisableJoystick 1`, which sets it. **Modern:** the engine does not use DirectInput joysticks, so it does nothing ([`MODERN.md`](MODERN.md), EN-21). |

"Always run" is a profile setting (`AlwaysRun`, Game: "Always run"). It
has no variable.

## Game and HUD

| Variable | Default | What it does |
|---|---|---|
| `Difficulty` | profile: 1 | 0 Easy, 1 Normal, 2 Hard, 3 Impossible. Game: "Difficulty". |
| `Subtitles` | profile: 0 | Subtitles. Game: "Subtitles". |
| `Gore` | profile: 1 | Blood. Game: "Blood". Always 0 in the low-violence version. |
| `HUDLayout` | profile: 0 | The HUD style. No menu. |
| `HeadBob`, `WeaponSway` | profile: 0.6, 0.6 | Head bob and weapon sway, 0 to 1. Game: "Head bob", "Weapon sway". |
| `MessageDuration` | profile: 1 | How long messages stay, as a multiple. Game: "Message duration". |
| `AutoWeaponSwitch` | profile: 1 | Change to a better weapon when you pick it up. Game: "Auto-switch weapons". |
| `VehicleContour` | profile: 1 | The vehicle tilts with the ground. Game: "Vehicle Contouring". |
| `CrosshairRed`, `CrosshairGreen`, `CrosshairBlue`, `CrosshairAlpha` | profile: 31, 255, 255, 127 | The color of the crosshair, 0 to 255. Crosshair screen. |
| `CrosshairStyle`, `CrosshairDynamic` | profile: 0, 1 | The style of the crosshair. 1 scales it with the accuracy of the weapon. Crosshair: "Style", "Dynamic scaling". |
| `DrawInterface` | 1 | 0 hides all the HUD (for screenshots). |
| `MuzzleLight`, `EnableWeatherFX` | 1, 1 | The light of a muzzle flash; weather effects. |
| `EnableDamageFX` | 1 | 0 disables the screen effects of damage. |
| `LeanAngle`, `LeanOutTime`, `LeanCenterTime` | 3, 0.5, 0.5 (shipped 8, 0.15, 0.2) | How far the player leans, in degrees, and how fast, in seconds. |
| `PlayerGravity` | -2000 | The gravity of the player. |
| `FallDamageMinHeight`, `FallDamageMaxHeight` | 300, 500 (shipped 768 for the maximum) | A fall higher than the first value causes damage. The damage increases up to the second value. |
| `NoMovies` | 0 | 1 skips the intro movies. `DisableMovies 1` (the launcher's "Disable Movies") does the same. |
| `ActivateOverride` | `" "` | When the value does not start with a space, the Activate key runs the value as a console line ([`CONSOLE.md`](CONSOLE.md)). |

## Multiplayer

| Variable | Default | What it does |
|---|---|---|
| `UpdateRate` | 10; 60 from the first start | Server updates for each second to ask for. The game sets 60 one time, and `UpdateRateInitted 1`. |
| `BandwidthTargetClient` | 256000 (shipped 1536000) | Your send bandwidth, in bits for each second. The connection setting of the profile writes it. |
| `CSendRate` | 15 | Your position updates to the server, for each second. |
| `IgnoreTaunts` | 0 | 1 does not play and does not send taunts. |
| `MasterDomain` | `333networks.com` | **Modern:** the domain of the Internet server list; the host is `master.<domain>`. Set it in `autoexec.cfg`, or with `+MasterDomain` on the command line ([`MODERN.md`](MODERN.md), GS-2). |

The player name, the player model and the host settings are in the
profile. They are not variables.

## Start-up

The game reads these one time, from the command line (as `+Name value`).

| Variable | What it does |
|---|---|
| `runworld` | `+runworld <world>` starts a single-player game in that level. |
| `join`, `password`, `gametype` | `+join <address>` joins a server, with that password, as that game type: `Cooperative`, `Deathmatch`, `TeamDeathmatch`, `DoomsDay` or `Demolition`. The names are case-sensitive. With no game type, the game uses `Deathmatch`. |
| `publicserver` | With `join`: `0` joins without the NAT negotiation of GameSpy. The default is 1. |
| `host` | `+host 1` hosts a game with the host settings of the current profile. |
| `skiptitle` | `+skiptitle 1` goes directly to the main menu. |
| `Mod` | The name of the mod to play. With no value, the mod is "Retail". The launcher sends `+mod` for a mod that you select. |
| `multiplayer` | The launcher sends 0 or 1. |

## Launcher options

The launcher's Options dialog sends these variables. The game reads them
when it starts.

| Variable | Launcher option | Effect |
|---|---|---|
| `DisableSound` | "Disable Sound" | No sound. |
| `DisableMusic` | "Disable Music" | No music. |
| `DisableMovies` | "Disable Movies" | No movies. |
| `DisableJoystick` | "Disable Joysticks" | Sets `JoystickDisable 1`. |
| `DisableTripBuf` | "Disable Triplebuffering" | Sets `BackBufferCount 1`. The Performance screen disables "Triple buffering". |
| `DisableHardwareCursor` | "Disable Hardware Cursor" | No hardware cursor. |
| `DisableHardwareSound` | "Disable Hardware Sound" | No hardware 3D sound provider. |
| `DisableSoundFilters` | "Disable Sound Filters" | Sets `SoundFilters 0`. |
| `LockableBackBuffer` | "Enable Screenshots" | A lockable back buffer. |
| `RestoreDefaults` | "Restore Defaults" | See "How variables work". |

## Debugging

| Variable | Default | What it does |
|---|---|---|
| `ErrorLog`, `ErrorLogFile`, `AlwaysFlushLog` | 0, `error.log`, 0 | 1 writes all the console text to the file. Set it before start-up, in `autoexec.cfg` or on the command line. `AlwaysFlushLog 1` flushes the file after each line. |
| `TraceConsole` | 0 | 1 also sends the console text to the debugger (`OutputDebugString`). |
| `DebugLevel` | 0 | How much debug text the engine and the game write. |
| `ShowConnStats`, `ShowFileAccess`, `InputDebug` | 0 | Write network statistics, each file that opens, input device activity. |
| `HighPriority` | 0 | 1 runs the game at high process priority. |
| `alwaysfocused` | 0 | 1 keeps the world of the local server in operation while the game is not the active window (single player). |
| `LatencySim`, `DropRate` | 0 | Simulate network lag and packet loss. |

## Server (`s_autoexec.cfg`)

| Variable | Default | What it does |
|---|---|---|
| `DamageScale`, `HealScale` | 1, 1 | Multiply all damage and all healing. |
| `TimeScale` | 1 | The speed of the game. |
| `BodyLifetime` | 30 | The time, in seconds, that a body stays. |
| `CanShowDims` and `ShowDims` | 0 | When both are 1, the server draws the bounding box of each object. |
| `ShowTriggers` | 0 | Write the trigger messages. `FilterTriggerMsgs` limits them. |
| `ShowGameTime` | 0 | Write the game time. |
| `Say` | (empty) | Send the text to all players as `HOST: <text>`, then clear the value. |

## Variables that do nothing

The shipped `autoexec.cfg` has variables that nothing in Contract J.A.C.K.
reads. Some of them are: `RenderDll` (the renderer is in the engine),
`TripleBuffer` (use `BackBufferCount`), `RunLock` (always run is a profile
setting), `LodOffset`, `LightSaturate`, `FastLight`, `DrawShadows`,
`DrawPortals`, `EnvMapWorld`, `ModelShadowProj`, `CrosshairColorR`,
`CrosshairColorG`, `CrosshairColorB`, `FadeBodies`, `ObjectiveMessages`,
`PickupMessageDuration`, `ImpactFXLevel`, `SendBandwidth`, `screendepth`,
`musictype`, `EnableRetailLevels`, `NumRuns` and `ProfileName` (the game
reads the current profile from the registry, or from `settings.ini` in the
modern build).

The Performance screen's "Environment bump mapping" writes
`envbumpmapenable`, but nothing reads this variable.

`ConsoleEnable` changes nothing that you can see: the game does not draw
its console. The `obtuse` cheat changes it ([`CONSOLE.md`](CONSOLE.md)).
