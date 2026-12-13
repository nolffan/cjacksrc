# The retail game's layout, for ext/tools/retailextract.py (it reads this file
# from build/; see its header): Contract J.A.C.K. (Europe) with the English
# 1.1 update, as build/discs.py installs it (out/retail/contract-jack-eu-1.1,
# build/retail.sh). build/retailextract.py and build/mkinstall.py read it too.

# The archives of the retail install the game directory takes, under their
# installed names: the discs' (GameDLL.rez holds the 1.0 game DLLs; our copy
# has every PE entry zeroed). The 1.1 update's data ships with the release
# instead (assets/README.md): build/all.sh packs assets/rez/ -- what
# Update_v1x1.rez carries besides the three game DLLs -- into cjacksrc.rez.
# The retail install's Update_v1x1.rez stays the source of the 1.1 game DLLs
# the scoring compares against (REFERENCE_GAME).
REZ = ["Engine.REZ", "Game.rez", "GameDLL.rez", "Sound.rez"]

DATA_DIRS = ["Movies"]
RETAIL_COPIES = [("autoexec.cfg", "autoexec.cfg.retail"),
                 ("Profiles/Default.prf", "Default.prf.retail")]

# Bink, and the Microsoft C, C++ and MFC 7.1 runtime setup installs.
THIRD_PARTY_NAMES = {"binkw32.dll", "mfc71.dll", "msvcp71.dll", "msvcr71.dll"}

# The engine's binaries, ours to build: GameSpy.dll is Monolith's
# Game/Libs/GameSpy around GameSpy's SDK, which the engine and the game
# DLLs both import.
BUILT_ENGINE = ["Lithtech.exe", "server.dll", "SndDrv.dll", "ltmsg.dll", "GameSpy.dll"]

# The retail images the checks compare against: the engine, the launcher
# and the dedicated server, and the game DLLs 1.1 runs -- CShell, Object and
# CRes from Update_v1x1.rez (last in its rez stack), ClientFx and SRes,
# which the update does not replace, from GameDLL.rez.
REFERENCE = BUILT_ENGINE + ["ContractJack.exe", "ContractJackServer.exe"]
REFERENCE_GAME = [("CSHELL.dll", "CShell.dll", "Update_v1x1.rez"),
                  ("OBJECT.lto", "Object.lto", "Update_v1x1.rez"),
                  ("CRES.dll", "CRes.dll", "Update_v1x1.rez"),
                  ("CLIENTFX.fxd", "ClientFx.fxd", "GameDLL.rez"),
                  ("SRES.dll", "SRes.dll", "GameDLL.rez")]

OPEN_RUNTIME = [
    ("binkw32.dll", "src/modern/binkw32 + ext/ffmpeg: our Bink player"),
]

# --- the public archive's install scripts (build/mkinstall.py) ------------
# The game's data is copied out of the player's own disc images -- the
# European or the USA release's two discs (their InstallShield 6 cabinets
# span both: data1.cab, data2.cab on disc 1, data3.cab on disc 2) -- by
# build/game-scripts/linux-install.sh, windows-install.ps1 and
# mac-install.command, with the list build/mkinstall.py writes from
# build/retail-files.txt (the discs, and where each file is on them). The
# 1.1 update's data ships with the release (cjacksrc.rez), so they ask for
# the discs alone. Each script also has the modes --prepare and --verify
# (docs/INSTALL.md, "Manual install"). The scripts copy no text of the
# discs, thus RETAIL.sha256 is the same for each edition. INSTALL_TAG is the
# word in the scripts' data markers (__CJACK_INSTALL_DATA__, #__CJACK_PS__,
# CJACKINSTALL); INSTALL_BAT_HEADER is the .bat's header. The .bat gives
# the mode to the PowerShell in CJACKSRC_MODE, not as an argument:
# `powershell -File` reads `--prepare` as the name of a parameter.
INSTALL_TAG = "CJACK"
INSTALL_BAT_HEADER = r"""@echo off
rem windows-install.bat -- install the game data from your Contract J.A.C.K. discs.
rem
rem   Drop the images of both discs of Contract J.A.C.K. (the European or
rem   the USA release) onto this file -- or put them in this folder or the
rem   one above it and double-click it. An image is a plain
rem   .iso, redump's .bin (or its .cue), or redump's .zip download; a .bin or
rem   .zip is first converted to a temporary .iso in this folder (about
rem   0.7 GB a disc, removed at the end).
rem
rem   windows-install.bat --prepare   prepares the retail files that you
rem                                   copied here yourself: zeros over the
rem                                   retail game DLLs in the .rez archives
rem   windows-install.bat --verify    checks the retail files here against
rem                                   RETAIL.sha256
rem
rem It checks each image's SHA-256, copies the game's data out of them into
rem this folder and checks every file it writes. Then it does what
rem --prepare and --verify do. Nothing is installed or run from them, and
rem nothing else is changed.
setlocal
set "CJACKSRC_SELF=%~f0"
set "CJACKSRC_PS1=%TEMP%\cjack-install-%RANDOM%%RANDOM%.ps1"
set "CJACKSRC_MODE=install"
if /i "%~1"=="--prepare" set "CJACKSRC_MODE=prepare"
if /i "%~1"=="--verify" set "CJACKSRC_MODE=verify"
powershell -NoProfile -ExecutionPolicy Bypass -Command "$t=[IO.File]::ReadAllText($env:CJACKSRC_SELF); $m='#'+'__CJACK_PS__'; $a=$t.IndexOf($m); $b=$t.IndexOf($m,$a+1); [IO.File]::WriteAllText($env:CJACKSRC_PS1,$t.Substring($a,$b-$a))"
if errorlevel 1 goto failed
if not "%CJACKSRC_MODE%"=="install" goto mode
powershell -NoProfile -ExecutionPolicy Bypass -File "%CJACKSRC_PS1%" "%~f0" %*
goto ran
:mode
powershell -NoProfile -ExecutionPolicy Bypass -File "%CJACKSRC_PS1%" "%~f0"
:ran
set "CJACKSRC_RC=%errorlevel%"
del "%CJACKSRC_PS1%" 2>nul
pause
exit /b %CJACKSRC_RC%
:failed
echo Could not start PowerShell.
pause
exit /b 1"""
