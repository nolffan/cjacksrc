#!/usr/bin/env bash
# THE build: Contract J.A.C.K. in out/cjack-legacy-release/, with every
# binary compiled here and the data taken from the retail game.
#
#   make                    (on the host: builds the docker image, installs
#                            and checks the retail game, runs this in a
#                            container)
#   build/all.sh            (inside the build container, e.g. `make shell`)
#
# Needs: the toolchain (ext/toolchains/, see ext/toolchains/README.md), Wine (the
# build container has it), and the retail game, Contract J.A.C.K. (Europe)
# with the English 1.1 update, as build/discs.py installs it from your own
# disc images and update (out/retail/contract-jack-eu-1.1/, build/retail.sh;
# `make retail`). It only reads that directory.
#
# CJACKSRC_NODISCS=1 builds without the retail game (the CI build, `make
# NODISCS=1`, for any variant). Every binary is the same as with the retail
# game: the art they are compiled with is committed (assets/art/). But
# steps 1 and 2 copy no game data and no Bink or Microsoft runtime: they
# write only the manifest's rows of those files (build/retailextract.py,
# from build/retail-files.txt). The game directory is out/<name>-nodiscs/,
# with NOT-PLAYABLE.txt in it: without the .rez archives it does not play.
# Step 6 makes only its public archive, the same as a build with the retail
# game makes; installed from the discs, that one plays.
#
# The steps, in order:
#   1. resources          the game's data from the retail game: the .rez
#                         archives (with the retail game DLLs inside them
#                         zeroed), the movies, the shipped autoexec.cfg and
#                         default profile. No binary.
#   1b. assets            the 1.1 update's data, committed in assets/rez/
#                         (assets/README.md), packed into cjacksrc.rez by
#                         lithtools' lithrez with a fixed time.
#   2. third-party runtime  Bink (binkw32.dll) and the Microsoft C++ and MFC
#                         7.1 runtime DLLs, from the retail game: licensed
#                         binaries with no source. The modern build
#                         (CJACKSRC_MIDDLEWARE=open, set by build/variant.sh)
#                         takes only the Microsoft runtime from the retail
#                         game, and our own binkw32.dll -- a Bink player on
#                         FFmpeg, built from src/modern/binkw32/ and the
#                         ext/ffmpeg submodule by build/ext.sh (MODERN.md
#                         X-1).
#   3. compile            every workspace build/build.mk knows of that is in
#                         the tree, all at once (one job per CPU;
#                         CJACKSRC_JOBS=<n> to change it) and only what
#                         changed since the last build.
#   4. assemble           the built binaries into out/cjack-legacy-release/:
#                         the game DLLs in the custom/ rez directory, last in
#                         the rez stack (cjackcmds.txt); the engine, the
#                         dedicated server and the launcher in the game's
#                         root. A binary whose source is not here yet
#                         (docs/PLAN.md) is left out, and said so: the game
#                         runs only once every one of them is built.
#   5. audit              every PE file in out/cjack-legacy-release/ listed
#                         with its origin; the build fails if any is
#                         unaccounted for or if a .rez archive still holds
#                         one.
#   6. package            out/cjack-legacy-release-private.tar.gz: the game
#                         directory as one file, and -public.tar.gz: the same
#                         without the retail game's files, which its install
#                         scripts copy out of the player's own disc images
#                         (build/package.sh, build/mkinstall.py).
#
# Before step 3, the launcher's and the server's art, committed in
# assets/art/, goes where their resource scripts include it from
# (build/appres.py install, in build/compile.sh). With the retail game, the
# build first checks assets/art/ against the retail binaries' resources,
# and assets/rez/ against the retail Update_v1x1.rez (step 2b; make
# art-check).
set -e
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

# Wine and the toolchain live in the build container: on the host, use make.
if ! command -v wine >/dev/null 2>&1; then
    echo "error: no wine here -- run \`make\` from the repository root (it runs this" >&2
    echo "       script in the build container), or run it inside \`make shell\`." >&2
    exit 1
fi
export WINEDEBUG=-all

cd "$REPO"
source build/retail.sh
OUT="${CJACKSRC_GAME_OUT:-out/cjack-legacy-release}"
NODISCS=
if [ "${CJACKSRC_NODISCS:-0}" = 1 ]; then
    NODISCS=1
    RETAIL=-
    # not the game directory of a real build: this one does not play
    # (build/variant.sh gives its own, out/<name>-nodiscs)
    OUT="${CJACKSRC_GAME_OUT:-out/cjack-legacy-release-nodiscs}"
else
    RETAIL="$(retail_dir)"
    retail_verify
fi
T0=$(date +%s)
step() { echo; echo "######## $* ($(( $(date +%s) - T0 ))s)"; }
B=src/Game/built/Final
E=src/Engine/built/Final
BUILT=(
    "$B/ClientShellDLL/CShell.dll"      custom/cshell.dll
    "$B/ObjectDLL/Object.lto"           custom/object.lto
    "$B/ClientFxDLL/ClientFx.fxd"       custom/clientfx.fxd
    "$B/ClientRes/TO2/CRes.dll"         custom/cres.dll
    "$B/ServerRes/TO2/SRes.dll"         custom/sres.dll
    "$B/ServerApp/ContractJackServer.exe"  ContractJackServer.exe
    "$B/Launcher/ContractJack.exe"      ContractJack.exe
    "$B/libs/GameSpy/GameSpy.dll"       GameSpy.dll
    "$E/Lithtech/Lithtech.exe"          Lithtech.exe
    "$E/server/server.dll"              server.dll
    "$E/snddrv/SndDrv.dll"              SndDrv.dll
    "$E/ltmsg/ltmsg.dll"                ltmsg.dll
)
case "${CJACKSRC_CFLAGS:-}" in
    *CJACKSRC_MODERN*) BUILT+=("$B/Launcher/ContractJackLauncher.exe" ContractJackLauncher.exe) ;;
esac

if [ -n "$NODISCS" ]; then
    step "1. resources: without the retail game, only the manifest rows of its data -> $OUT"
    mkdir -p "$OUT"
    cat > "$OUT/NOT-PLAYABLE.txt" <<EOF
This directory was built without the retail game (NODISCS=1). It has no
game data (no .rez archives of the discs, no movies, no Bink): it does not
play. The playable form is its public archive,
$(basename "$OUT" -nodiscs)-public.tar.gz beside it: unpack it into an
empty directory, then run its install script with your two disc images
(README.md, "Building").
EOF
else
    step "1. resources: game data from $RETAIL -> $OUT"
    rm -f "$OUT/NOT-PLAYABLE.txt"
fi
python3 build/retailextract.py resources "$RETAIL" "$OUT"
# autoexec.cfg and the default profile start as the shipped ones (the game
# rewrites them); a rebuild keeps the player's.
mkdir -p "$OUT/Save" "$OUT/custom" "$OUT/Profiles"
if [ -z "$NODISCS" ]; then
    [ -f "$OUT/autoexec.cfg" ] || cp "$OUT/autoexec.cfg.retail" "$OUT/autoexec.cfg"
    [ -f "$OUT/Profiles/Default.prf" ] || cp "$OUT/Default.prf.retail" "$OUT/Profiles/Default.prf"
fi
bash build/cjackcmds.sh > "$OUT/cjackcmds.txt"
# linux-run.sh: start the game with the host's Wine, through our
# ContractJack.exe; linux-server.sh: a dedicated server,
# ContractJackServer.exe, headless under xvfb-run (build/game-scripts/;
# usage in their headers). On Windows, ContractJack.exe is the way in. The
# legacy build's launcher and server read the retail installer's registry
# values, which the Linux scripts write; the modern build's need none
# (MODERN.md APPS-5, APPS-7), so its copies are marked modern.
MODERN=
case " ${CJACKSRC_CFLAGS:-} " in *" CJACKSRC_MODERN "*|*"/D CJACKSRC_MODERN"*) MODERN=1 ;; esac
for s in linux-run.sh linux-server.sh; do
    sed "s/^MODERN=\$/MODERN=$MODERN/" "build/game-scripts/$s" > "$OUT/$s"
    chmod +x "$OUT/$s"
done

step "1b. assets: the 1.1 update's data (assets/) -> $OUT/cjacksrc.rez"
# The 1.1 update's data ships with the release (assets/README.md): what its
# Update_v1x1.rez carries besides the game DLLs, packed into cjacksrc.rez by
# lithtools' lithrez (build/lithrez.sh) with a fixed time (the update's
# readme's date), so the archive is the same bytes on every build.
# build/retail.py keeps the retail Update_v1x1.rez out.
bash build/lithrez.sh
rm -f "$OUT/Update_v1x1.rez"                 # the retail archive, before assets/
out/lithrez/lithrez c "$OUT/cjacksrc.rez.part" assets/rez --time 1067472000 >/dev/null
mv "$OUT/cjacksrc.rez.part" "$OUT/cjacksrc.rez"
printf 'asset assets/rez (lithrez)\tcjacksrc.rez\n' >> "$OUT/MANIFEST.txt"
echo "   cjacksrc.rez  <-  assets/rez/ ($(find assets/rez -type f | wc -l) files)"

if [ -n "$NODISCS" ]; then FROM="without the retail game, only the manifest rows of"; else FROM="from $RETAIL:"; fi
if [ "${CJACKSRC_MIDDLEWARE:-retail}" = open ]; then
    step "2. open runtime: our Bink player on FFmpeg (build/ext.sh); $FROM the Microsoft runtime"
    bash build/ext.sh
    python3 build/retailextract.py thirdparty "$RETAIL" "$OUT" open
    python3 build/retailextract.py openruntime "${CJACKSRC_EXT_OUT:-out/ext}" "$OUT"
else
    step "2. THIRD-PARTY RUNTIME: $FROM Bink and the Microsoft runtime"
    python3 build/retailextract.py thirdparty "$RETAIL" "$OUT"
fi

# assets/art/ (which build/compile.sh installs for the resource scripts) and
# assets/rez/ must be the retail game's (not checked without it; make
# progress checks it too)
if [ -z "$NODISCS" ]; then
    step "2b. assets/art/, assets/rez/: checked against the retail game"
    python3 build/appres.py check "$RETAIL"
    python3 build/retailextract.py assets check "$RETAIL"
fi

step "3. compile: the workspaces (build/compile.sh: build/build.mk, ${CJACKSRC_JOBS:-$(nproc)} jobs)"
bash build/compile.sh all
missing=()
for ((i = 0; i < ${#BUILT[@]}; i += 2)); do
    [ -f "${BUILT[i]}" ] || missing+=("${BUILT[i+1]}")
done

step "4. assemble: the built binaries -> $OUT"
for ((i = 0; i < ${#BUILT[@]}; i += 2)); do
    [ -f "${BUILT[i]}" ] || continue
    cp "${BUILT[i]}" "$OUT/${BUILT[i+1]}"
    printf 'built %s\t%s\n' "${BUILT[i]}" "${BUILT[i+1]}" >> "$OUT/MANIFEST.txt"
    echo "   ${BUILT[i+1]}  <-  ${BUILT[i]}"
done
# one row per file: the manifest is rewritten by the next step's tool
python3 - "$OUT/MANIFEST.txt" <<'PY'
import os, sys
p = sys.argv[1]
# (built without the retail game: its rows stand for files that are not here)
nodiscs = os.path.exists(os.path.join(os.path.dirname(p), "NOT-PLAYABLE.txt"))
rows = {}
for line in open(p).read().splitlines():
    if "\t" in line and not line.startswith("#"):
        origin, path = line.split("\t", 1)
        # a file an older build put here and this one removed
        if os.path.exists(os.path.join(os.path.dirname(p), path)) or \
                (nodiscs and origin.startswith(("data ", "THIRD-PARTY "))):
            rows[path] = origin
with open(p, "w") as f:
    f.write("# origin<TAB>path, one row per file build/all.sh put here\n")
    for path in sorted(rows, key=str.lower):
        f.write(f"{rows[path]}\t{path}\n")
PY

step "5. audit: every PE file in $OUT"
python3 build/retailextract.py audit "$OUT"

# (CJACKSRC_PACKAGE=0 skips it: build/variant.sh packages its game directory
# itself)
if [ "${CJACKSRC_PACKAGE:-1}" = 1 ] && [ -n "$NODISCS" ]; then
    step "6. package: $OUT -> $(dirname "$OUT")/$(basename "$OUT" -nodiscs)-public.tar.gz (no private archive without the retail game)"
    bash "$REPO/build/package.sh" "$OUT" "$(basename "$OUT" -nodiscs)"
elif [ "${CJACKSRC_PACKAGE:-1}" = 1 ]; then
    step "6. package: $OUT -> $OUT-private.tar.gz, -public.tar.gz"
    bash "$REPO/build/package.sh" "$OUT"
fi

if [ -n "$NODISCS" ]; then
    step "done: $OUT ($(( $(date +%s) - T0 ))s) -- built without the retail game: it does not play (NOT-PLAYABLE.txt); its public archive, installed from the discs, does; check the build with make progress-ci"
elif [ ${#missing[@]} -gt 0 ]; then
    step "done: $OUT ($(( $(date +%s) - T0 ))s) -- not playable yet: no source yet for ${missing[*]} (docs/PLAN.md)"
else
    step "done: $OUT ($(( $(date +%s) - T0 ))s)"
fi
