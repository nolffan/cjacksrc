# Console commands

This file lists the console commands of Contract J.A.C.K.: the engine's
client and server commands, the game's commands, the multiplayer server's
SCMD commands, and the cheat codes. Variables (`Name value`) are listed in
[`VARIABLES.md`](VARIABLES.md). The other changes of the modern build are
in [`MODERN.md`](MODERN.md).

Command names and variable names are not case-sensitive. Spaces separate
the arguments. Put quotes around an argument that contains spaces. Cheat
codes are different: type them in lower case.

## How to run commands

| Build | Console |
|---|---|
| Retail | There is no console that a player can open. The engine keeps a console, but it does not draw it and does not give it keys. |
| Modern | The key to the left of `1` (backquote on a US keyboard), or Shift+Esc, opens the console. The same key, or Esc, closes it. `ConsoleEnable 0` keeps it closed. Up and Down recall lines, Tab completes names, Page Up and Page Down scroll. In single player, the game pauses while the console is open ([`MODERN.md`](MODERN.md), EN-10, CL-10). |

In the modern build, type commands and variables in the console. You can
also run commands and set variables from these places (both builds):

- **The command line.** Put `+Name value` on the command line of
  `Lithtech.exe`, or in the file that `-cmdfile` names. Each `+Name` takes
  one argument: the word after it. The launcher starts the engine with
  `-cmdfile launchcmds.txt`. It adds the text of the command-line box in
  its Options dialog, and its own command-line arguments. The launcher is
  `ContractJack.exe` in the retail build and `ContractJackLauncher.exe` in
  the modern build. In the modern build, `ContractJack.exe` starts the game
  directly, with the same command line. `linux-run.sh` gives its arguments
  to `ContractJack.exe`, for example `./linux-run.sh +Exec mycmds.cfg`.
- **`autoexec.cfg`**, then **`display.cfg`**. Use `-config <file>` and
  `-display <file>` for other names. Put one command or variable on each
  line.
- **A file that `Exec` runs**, for example `+Exec mycmds.cfg` on the
  command line.

These three run one time, when the engine starts. The engine sets all the
variables first, then it runs all the commands. At that time the game DLL
is not loaded. Thus only the engine's client commands (section 1) are
available. The game commands (section 3) and `Cheat` are not registered
yet, so they do not run.

The game does not write `autoexec.cfg`. The engine reads it at start,
but it does not save it when the game stops (Lithtech.exe 0x40f880). Thus
the lines that you write in it stay.

**During play** in the retail build, use the variable `ActivateOverride`. When its value does
not start with a space, the Activate key runs the value as a console line.
It does not activate the object. This occurs when you aim at an object
that you can activate. Space during a cut-scene also runs it. Example:
`+ActivateOverride "ChaseToggle"`. To activate objects again, set the
value to `" "` (one space).

**Output.** Commands write their text to the engine console, which only
the modern build shows. `+ErrorLog 1` copies all the console text to
`error.log`. The variable `ErrorLogFile` gives a different file name.

**Cheat codes.** Type them in the chat line. The shipped controls open it
with `T` (SendMessage), or with `Y` (TeamMessage) in team games only. The
chat line opens only while you play.

## 1. Engine client commands

| Command | Arguments | What it does |
|---|---|---|
| `quit` | | Stop the game. |
| `World` | `<name>` | Start a game on a world. Give the path from the root of the game data. The engine adds `.dat` if it is missing. The game's own method is the `runworld` variable ([`VARIABLES.md`](VARIABLES.md), "Start-up"). |
| `serv` | `<command ...>` | Run the remaining text on the server's console. The server accepts it only from its local client (single player, or the host). |
| `Exec` | `<file>` | Run a file of commands and variables. |
| `Set` | | Write all the client variables and their values. |
| `ListCommands` | | Write the names of the engine's commands. |
| `Bind` | `<device> <trigger> <action> [...]` | Bind a key or a button to one or more actions. It removes the old bindings of the trigger first. |
| `RangeBind` | `<device> <trigger> <low> <high> <action> [...]` | Bind ranges of an axis to actions. Repeat `<low> <high> <action>` for each range. |
| `Scale` | `<device> <trigger> <scale>` | Set the scale of an axis. |
| `RangeScale` | `<device> <trigger> <scale> <min> <max> <precenter>` | Set the scale and the range of an axis. It tests for 5 arguments, but it reads 6. |
| `AddAction` | `<name> <number>` | Make an input action. |
| `EnableDevice` | `<device>` | Enable an input device, for example `"##mouse"`. |
| `ListInputDevices` | | Write the list of input devices. |
| `SSFile` | `<name>` | Set the base name of screenshots. F8 saves `<name><N>.bmp` in the game directory. |
| `UpdateServer` | `0\|1` | `0` stops the update of the local server, so the game world stops. |
| `RenderCommand`, `RCom` | `<args ...>` | Send a command to the renderer. |
| `RestartRender` | `[dll]` | Start the renderer again. You can give a different `.ren` file. |
| `ResizeScreen` | `<width> <height>` | Change the resolution. If the new resolution fails, the engine goes back to the old one. |
| `RestartConsole` | | Reset the console. |
| `MoveConsole` | `[Top\|Bottom\|Middle\|Full\|l t r b]` | Write or set the rectangle of the console. |
| `RebindTextures` | | Release the loaded textures, so that the engine loads them again. |
| `LogTextureInfo` | `<file.csv>` | Write the loaded textures to a CSV file: name, loaded, memory, size, mipmaps. |
| `ModelAdd` | `<r> <g> <b>` | Add light to all models. Each value is 0 to 250. |
| `ShowTicks` | `ALL\|NONE\|SUMMARY\|RENDER\|GAME\|ENGINE\|GRAPH ...` | Enable or disable the timing counters. With no argument, it writes the list of sections. |
| `ShowVersionInfo` | | Write the version, the build number and the date of the engine. **Retail:** the game crashes, because the command calls a null function. The modern build has the fix ([`MODERN.md`](MODERN.md), EN-3). |
| `ConsoleHistory` | | Write the command history. |
| `ClearHistory` | | Clear the command history. |
| `WriteHistory` | `<file>` | Save the command history to a file. |
| `ReadHistory` | `<file>` | Load the command history from a file. |
| `HeapCompact` | | Compact the memory heap. |
| `Mem` | | Writes that the memory commands are not available in this build. |
| `BlastServer` | | Does nothing (debug builds only). |

## 2. Engine server commands

These commands run on the server. You can send them in two ways:

- The command box of the dedicated server (`ContractJackServer.exe`).
  The box runs each line on the server's console. A line that starts with
  `scmd` is an SCMD command (section 4).
- `serv <command>` from the local client.

The server reads `s_autoexec.cfg` when it starts, but only for variables.

| Command | Arguments | What it does |
|---|---|---|
| `world` | `<name> [0]` | Start a world on the server. With `0`, the server loads the world without its objects. |
| `SpawnObject` | `<class> ["props"]` | Make an object 200 units from the first player, along the Z axis of the world. Example: `SpawnObject PlayerVehicle (VehicleType Snowmobile)`. The `rosebud` cheat runs this line. |
| `objectinfo` | | Count the objects by class: total, active, and memory. |
| `ShowGameVars` | | Write all the server variables. |
| `ShowUsedFiles` | | Write the list of files that the server opened. |
| `DisableWMPhysics` | | Give box physics to all objects. |
| `Mem` | | Writes that the memory commands are not available in this build. |
| `ExhaustMemory` | | Does nothing (debug builds only). |

## 3. Game commands

The client game registers these commands when it loads. In the retail
build, you can run them only through `ActivateOverride` (see above); in
the modern build, also in the console. The
commands marked *server* send a message to the game server.

| Command | Arguments | What it does |
|---|---|---|
| `Cheat` | `<code> [args]` | Run a cheat code (section 5). |
| `ChaseToggle` | | Change between first-person and third-person view. You must be alive and not zoomed. It also works in single player in the retail build. |
| `FragSelf` | | Kill yourself. *server* |
| `ExitLevel` | | Complete the current level, as `maphole` does. Single player only. |
| `Teleport` | `<x> <y> <z>` | Does nothing. The final build does not include the player teleport. |
| `GetPos` | | **Modern only.** Show the player's position as `SetPos x y z`, in the level's coordinates (CL-10). |
| `SetPos` | `<x> <y> <z>` | **Modern only.** Move the player to the point, on the floor below it, looking the same way. Single player, alive only (CL-10). *server* |
| `Cmd` | `<command> <arg> [...]` | Send a command to the command manager of the server, as a trigger in a level does. You must give one or more arguments after the command name. *server* |
| `Trigger` | `<object> <message>` | Send a message of one word to the objects with that name. *server* |
| `List` | `<class>` | Write the objects of a class, and their positions, on the server's console. *server* |
| `Stimulus` | `<type> [multiplier]` | Make an AI stimulus at the position of the player. *server* |
| `RenderStimulus` | `[0\|1]` | Show the AI stimuli as spheres. The default is `1`. *server* |
| `Alpha` | `<object> <alpha>` | Set the alpha of an object with that name. *server* |
| `AddGoal` | `<AI> <goal> [name=value ...]` | Give a goal to an AI with that name. *server* |
| `RemoveGoal` | `<AI> <goal>` | Remove a goal from an AI with that name. *server* |
| `ClientFX` | `<fx> <object>` or `<fx> <x> <y> <z>` | Does nothing. The server does not have a handler for its message. |
| `Music` | `I\|PS\|PM\|V\|SS\|SM\|S\|P ...` | Control the DirectMusic score: intensity, a secondary segment, a motif, volume, stop, play. It needs two or more words. With fewer words, it writes the help. |
| `InitSound` | | Start the sound again. |
| `ReloadWeapons` | | Load the weapon attributes again. |
| `ReloadSurfaces` | | Load the surface attributes again. |
| `ReloadFX` | | Load the FX attributes again, then the weapons and the surfaces. |
| `Health`, `MaxHealth`, `Armor`, `MaxArmor` | `<number>` | Set the number that the HUD shows. The real value does not change. |
| `Air` | `<percent>` | Set the air meter that the HUD shows. |
| `TestSubtitle` | `<string id>` | Show a subtitle from the string table. |
| `SimulateChat` | | Add 25 numbered test lines to the chat messages. |
| `EditFX` | `<scalefx>` | In a menu, move and scale a ScaleFX of the menu. |

## 4. SCMD: multiplayer server administration

In a multiplayer game, a line that starts with `scmd` is an administration
command. Type it in the chat line, or in the command box of the dedicated
server. The host must set "Allow SCMD" and an "SCMD Password". One
administrator at a time can log in with the password. `scmd` alone writes
the list of commands.

| Command | What it does |
|---|---|
| `scmd help` | Write the list of SCMD commands. |
| `scmd login <password>` | Log in as the administrator. |
| `scmd logout` | Log out. |
| `scmd listclients` | Write the list of players. |
| `scmd bootname <name>` | Kick a player by name. |
| `scmd bootid <id>` | Kick a player by client id. |
| `scmd banclient <id>` | Ban the IP address of a player, by client id. |
| `scmd addban <IP>` | Ban an IP address, for example `123.45.*`. |
| `scmd removeban <banid>` | Remove a ban. |
| `scmd listbans` | Write the list of banned IP addresses. |
| `scmd listmissions` | Write the list of missions in the campaign. |
| `scmd setmission <index>` | Go to a mission of the campaign. |
| `scmd nextmission` | Go to the next mission. |
| `scmd nextround` | Go to the next round of this level. |
| `scmd listgameoptions` | Write the list of game options. |
| `scmd setgameoption <id> <value>` | Set a game option. |

## 5. Cheat codes

Type a cheat code in the chat line (`T`). The codes are in lower case and
do not have the `mp` prefix of the development build. The game compares
the code exactly, so `GOD` is not a code. A code that works plays the
cheat sound.

In multiplayer, only `budonkadonk`, `nextmission` and `boot` do something.
The game accepts `maphole` too, but the server ignores it. In
multiplayer, the chat line sends all other codes to all players as an
ordinary chat message.

| Code | Effect | Single player | Multiplayer |
|---|---|---|---|
| `god` | God mode on or off | yes | no |
| `health` | Full health | yes | no |
| `armor` | Full armor | yes | no |
| `ammo` | Full ammunition | yes | no |
| `guns` | All weapons, with ammunition | yes | no |
| `kfa` | All weapons and ammunition, full health and armor | yes | no |
| `tears` | Ammunition does not decrease, on or off. When you set it on, you also get all weapons. | yes | no |
| `mods` | All modifications for the weapons that you carry | yes | no |
| `gear` | All gear items | yes | no |
| `gimmegun <weapon>` | One weapon, by name or number | yes | no |
| `gimmeammo <ammo>` | One ammunition type, by name or number | yes | no |
| `gimmemod <name>` | **Retail:** one **gear item**, by name or number (see below). **Modern:** one modification ([`MODERN.md`](MODERN.md), CL-52). | yes | no |
| `gimmegear <gear>` | **Retail:** not a code. **Modern:** one gear item, by name or number (CL-52). | modern only | no |
| `ewkkckmb <mod>` | **Retail only:** one modification, by name or number (see below). | retail only | no |
| `skillz` | Skill points: the points that the missions before this one give | yes | no |
| `poltergeist` | The AI cannot see you, on or off. The AI can still hear you. | yes | no |
| `pos` | Show your position on the screen, on or off | yes | no |
| `rosebud` | Make a snowmobile near you | yes | no |
| `baddaboom` | Explosions throw bodies far, on or off | yes | no |
| `maphole` | Complete the current level | yes | no |
| `nextmission` | Go to the next mission | yes | host only |
| `boot <name>` | Kick a player | no | host only |
| `budonkadonk` | Change between first-person and third-person view | **Retail:** no. **Modern:** yes (CL-53). | yes |
| `endgame` | Mark the game as complete, on or off. Then the single-player menu shows the chapter list. | yes | no |
| `build` | Show the build version | yes | no |
| `obtuse` | Change `ConsoleEnable`. **Retail:** the game does not draw the console, so you see nothing. **Modern:** 0 keeps the console closed (EN-10). | yes | no |

**`gimmemod` and `gimmegear` in the retail build.** The retail table of
codes has a mistake. The slot for `gimmemod` holds the text `ewkkckmb`, and
the slot for `gimmegear` holds `gimmemod`. Thus `gimmemod <name>` gives a
gear item, `gimmegear` is not a code, and `ewkkckmb <mod>` gives a
modification. The modern build puts each name in its correct slot
([`MODERN.md`](MODERN.md), CL-52; `RETAIL_BUGS.md`).

**`budonkadonk` in the retail build.** The retail final build handles this
code only in multiplayer. In single player, the code is accepted but
nothing occurs. The modern build also handles it in single player, as
`ChaseToggle` does ([`MODERN.md`](MODERN.md), CL-53; `RETAIL_BUGS.md`).

The game still recognizes the development cheats, but the final build
does nothing with them: `mpclip`, `mpteleport`, `mpwpos`, `mpwmpos`,
`mpbreachoffset`, `mplightscale`, `mplightadd`, `mpfov`, `mpboyisuck`,
`mptriggers`, `mpcamera`, `mpcampos`, `mpsavevehicle`.

**Automatic cheats.** You can also list cheats in `Attributes\ClientButes.txt`,
in the section `[Cheats]`, as `Cheat0 = "god"`, `Cheat1 = ...`. They run
each time you start to play in a level.
