#!/bin/sh
# linux-run.sh -- start Contract J.A.C.K. (built from source) with Wine,
# through ContractJack.exe: direct start in modern builds, the interactive
# launcher in legacy builds (built from src/Game/Launcher).
#
#   ./linux-run.sh [game args...]
#
# Modern builds start immediately using the same saved settings and wait
# until Lithtech.exe exits. Open ContractJackLauncher.exe in the same Wine
# prefix for the interactive launcher (Display and Options).
# Legacy builds: click "Play" and choose a detail setting on first run.
# The launcher starts Lithtech.exe with the game's archives; its
# Display and Options buttons set the renderer's resolution and the
# engine's options. Arguments are handed to the launcher, which passes them
# on to the engine after its own (later ones win), e.g.
#   ./linux-run.sh ++windowed 0                  full screen
#   ./linux-run.sh ++windowed 1                  a window, whatever Display says
#   ./linux-run.sh ++windowed 1 ++WindowMode 2   (modern build) a borderless
#                                                window over the whole desktop
#   ./linux-run.sh +DisableSound 1               no sound
#   ./linux-run.sh +DisableMovies 1              (modern build) no intro movies
#   ./linux-run.sh +DisableMovies 0              (legacy build) the intro movies on
#   ./linux-run.sh +JOIN <address>               join a multiplayer game
#   ./linux-run.sh --help                        this text
#
# The modern build starts as it was last left (Options > Display, or the
# launcher's Display: full screen, a window or a borderless window, and the
# resolution). A fresh install, where the game has never run, starts in a
# window, the largest that fits the desktop (of the desktop's shape if one
# does); on a Steam Deck (SteamDeck=1, which Steam sets) full screen at
# 1280x800. The launcher chooses that, as it does on Windows (MODERN.md
# APPS-31, APPS-32). The legacy build always starts in a window
# (++windowed 1, before the arguments, so ./linux-run.sh ++windowed 0 still
# asks for full screen): its Display has no window mode. The legacy
# build's intro movies are off (+DisableMovies 1, likewise before the
# arguments): RAD's binkw32.dll plays them, and its movies stall under some
# Wine setups. The modern build plays them, with its own binkw32.dll on
# FFmpeg (MODERN.md X-1).
#
# Environment:
#   WINEPREFIX   the Wine prefix to use (default: $HOME/.wine-cjack, created
#                on first run, so your own prefix is left alone)
#   WINE         the wine binary (default: wine)
#   WINEDEBUG    Wine's log channels (default: fixme-all)
#
# The modern build's launcher needs nothing from the registry (it plays the
# game in its own directory and keeps its settings under the user's key:
# MODERN.md APPS-5, APPS-7). The legacy build's is the retail one, which
# reads what the retail installer left in the registry, and this script
# writes that into its Wine prefix, under HKLM\Software\Monolith
# Productions\Contract Jack\1.0:
#   * InstallDir: this directory (the launcher changes to it).
#   * UpdateNum, UpdateCommandLine0: the archive it adds after its own
#     (Game.rez, GameDLL.rez, Sound.rez, custom): the 1.1 update's data,
#     which ships with this game as cjacksrc.rez, where its installer put
#     its archive -- and, after it, custom/ again, holding the game DLLs
#     built from source, so that no archive's copies of them override them
#     (later archives win).
# No disc is needed: the launcher only looks for one to install from.
# Multiplayer asks for a CD key the first time (Multiplayer > CD Key).
# On the first run autoexec.cfg -- the game's settings, rewritten on every
# exit -- starts as a copy of the shipped one (autoexec.cfg.retail).
#
# Speech: the characters' lines are MP3 (in WAV files). The modern build's
# SndDrv.dll decodes them itself (MODERN.md EN-50) and needs no codec. The
# legacy build's, retail's, decodes them through Windows' MP3 codec, and
# Wine's own (winemp3.acm) fails on the streamed lines -- they play as a
# drone of their first few samples -- so for the legacy build, on its first
# run in a prefix, this script installs Fraunhofer's MP3 codec, the one
# Windows ships, with winetricks (`winetricks -q l3codecx`; it downloads
# it). Without winetricks it says so and starts the game anyway;
# CJACKSRC_WINETRICKS=0 skips the step.
#
# Sound: the engine's SndDrv.dll plays through DirectSound, so it needs
# Wine's audio working on this machine (winecfg > Audio); +DisableSound 1
# runs without it. The music is DirectMusic, which Wine only partly
# implements; Microsoft's DirectMusic can be installed in the prefix:
#   WINEPREFIX=~/.wine-cjack winetricks dmband dmcompos dmime dmloader \
#       dmscript dmstyle dmsynth dmusic dmusic32 dswave gmdls
set -e
cd "$(dirname "$0")"
# a game directory built without the retail game (NODISCS=1) does not play
if [ -f NOT-PLAYABLE.txt ]; then cat NOT-PLAYABLE.txt >&2; exit 1; fi
case "${1:-}" in
--help|-h) sed -n '2,/^set -e$/{/^set -e$/d;p}' "./${0##*/}" | sed 's/^# \{0,1\}//'; exit 0 ;;
esac
WINEPREFIX="${WINEPREFIX:-$HOME/.wine-cjack}"
WINEDEBUG="${WINEDEBUG:-fixme-all}"
export WINEPREFIX WINEDEBUG
WINE="${WINE:-wine}"
command -v "$WINE" >/dev/null 2>&1 || { echo "linux-run.sh: '$WINE' not found -- install Wine (32-bit support needed)" >&2; exit 1; }
[ -f Game.rez ] || { echo "linux-run.sh: the game's data is not here yet -- run ./linux-install.sh first" >&2; exit 1; }

# The modern build (build/all.sh sets this when it installs the script).
MODERN=

[ -f autoexec.cfg ] || cp autoexec.cfg.retail autoexec.cfg
mkdir -p Save

# a prefix to set up: make it now if it does not exist yet
[ -d "$WINEPREFIX/dosdevices" ] || "$WINE" wineboot -i >/dev/null 2>&1 || true

# The speech's MP3 codec, once per prefix (winetricks logs what it
# installed); the legacy build's only: the modern build decodes MP3 itself
if [ -z "$MODERN" ] && [ "${CJACKSRC_WINETRICKS:-1}" != 0 ] && ! grep -qx l3codecx "$WINEPREFIX/winetricks.log" 2>/dev/null; then
    if command -v winetricks >/dev/null 2>&1; then
        echo "linux-run.sh: installing the MP3 codec the speech needs (winetricks l3codecx), once" >&2
        winetricks -q l3codecx >/dev/null 2>&1 ||
            echo "linux-run.sh: winetricks l3codecx failed -- the characters' speech may drone" >&2
    else
        echo "linux-run.sh: no winetricks -- install it and run" >&2
        echo "                WINEPREFIX=$WINEPREFIX winetricks l3codecx" >&2
        echo "              or the characters' speech drones (Wine's own MP3 codec fails on it)" >&2
    fi
fi

if [ -z "$MODERN" ]; then
    DIR="$("$WINE" winepath -w "$(pwd)" 2>/dev/null)"
    KEY='HKLM\Software\Monolith Productions\Contract Jack\1.0'
    # Both registry views: in a 64-bit prefix `wine reg` writes the 64-bit
    # one, while ContractJack.exe, a 32-bit program, reads HKLM\Software
    # through the 32-bit one (Wow6432Node). (A 32-bit prefix has one view;
    # the /reg:64 write then fails, harmlessly.)
    reg() { "$WINE" reg add "$@" /reg:32 /f >/dev/null 2>&1
            "$WINE" reg add "$@" /reg:64 /f >/dev/null 2>&1 || true; }
    reg "$KEY" /v InstallDir         /t REG_SZ    /d "$DIR"
    reg "$KEY" /v NetRegionCode      /t REG_SZ    /d EN
    reg "$KEY" /v UpdateNum          /t REG_DWORD /d 1
    reg "$KEY" /v UpdateCommandLine0 /t REG_SZ    /d '-rez cjacksrc.rez -rez custom'
fi

# the legacy build's launcher has no window mode: a window unless asked;
# and RAD's Bink, which it plays the movies with, stalls under some Wine
# setups: no movies unless asked. The modern build has neither problem.
LEGACY="++windowed 1 +DisableMovies 1"
[ -z "$MODERN" ] || LEGACY=""

exec "$WINE" ContractJack.exe $LEGACY "$@"
