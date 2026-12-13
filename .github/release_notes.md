<!--
The release text (.github/workflows/ci.yml, the job "release"):
{{TAG}}, {{ARCHIVE}} and {{REPO}} are filled in, and this comment is left out.
-->
## Download

| File | What it is |
|---|---|
| `cjacksrc-{{ARCHIVE}}.tar.gz` | **This is what you want**: Contract J.A.C.K. (1.1) built from source, the modern build. |
| `cjacksrc-debug-{{ARCHIVE}}.tar.gz` | The same build with debug information. For bug reporting. |

**Work in progress.** The reconstruction is not finished: see [where it stands](https://github.com/{{REPO}}/blob/{{TAG}}/README.md#where-it-stands) before expecting a game that plays from start to end.

**No game data is included beyond the free 1.1 update.** The update's data, which was a free public download, ships as `cjacksrc.rez`. A platform specific installer is included that copies the rest of the game's data from your own images of the two discs of the European or the USA release (read, not run).

Supported images (the redump dumps of the two discs; a plain `.iso`, a raw `.bin`/`.cue`, or a `.zip` of one):

- Europe: `Contract J.A.C.K. (Europe) (Disc 1)`, redump ID 69798, and `Contract J.A.C.K. (Europe) (Disc 2)`, redump ID 69799
- USA: `Contract J.A.C.K. (USA) (Disc 1)`, redump ID 12075, and `Contract J.A.C.K. (USA) (Disc 2)`, redump ID 12076

The two discs must be from one release. The two releases give the same files.

**No disc images?** You can copy the files from an installed game. Then run the installer with `--prepare` and then with `--verify`. [Manual install](https://github.com/{{REPO}}/blob/{{TAG}}/docs/INSTALL.md#manual-install) gives the list of files.

**Checksums.** `SHA256SUMS` lists the files of the archive: `sha256sum -c SHA256SUMS` passes immediately after unpacking. `RETAIL.sha256` lists the files from your discs, after the installation. The installer's `--verify` checks them, or `sha256sum -c RETAIL.sha256` (`shasum -a 256 -c` on a Mac).

## Install

**This is the whole game, not a patch.** For a first installation, unpack it into a new, empty directory and run the installer. **To upgrade, unpack it over your installed game** (the same build, legacy or modern): put the files of its directory into your game's directory, e.g. `tar xzf <archive> --strip-components=1 -C <game directory>`. Do not run the installer with your disc images again: the files from your discs, your saved games and your settings stay. Then run the installer with `--verify` (for example `./linux-install.sh --verify`) to check the files from your discs. [`INSTALL.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/INSTALL.md) is the full guide.

### Windows

Unpack the archive, drop both disc images onto `windows-install.bat`, then start `ContractJack.exe`.

### Linux

There's no native Linux build; the game is a Windows program, run under Wine or Proton.

```sh
tar xzf cjacksrc-{{ARCHIVE}}.tar.gz
cd cjacksrc-{{ARCHIVE}}
./linux-install.sh /path/to/disc1.zip /path/to/disc2.zip
./linux-run.sh
```

`./linux-run.sh --help` lists its options (a Wine prefix of its own, `~/.wine-cjack`; a window or full screen); `./linux-server.sh` runs a dedicated server, headless under `xvfb-run` when there is no display.

No codec or winetricks step is needed: the game decodes the characters' speech (MP3) itself, and plays the intro movies with its own Bink player.

### Mac

The game runs in CrossOver (or another Wine for macOS). Unpack the archive, put both disc images in its folder and double-click `mac-install.command`, then run `ContractJack.exe` in a CrossOver bottle with Run Command. If macOS will not open the script (it is downloaded and not signed), allow it in System Settings > Privacy & Security ("Open Anyway"), or run it in Terminal: `./mac-install.command disc1.zip disc2.zip`.

## What the modern build changes

Every change from the retail game, and what is planned, is in [`MODERN.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/MODERN.md); the retail game's own bugs it fixes are in [`RETAIL_BUGS.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/RETAIL_BUGS.md). Its `binkw32.dll` is our Bink player statically linked with [FFmpeg](https://ffmpeg.org) (LGPL-2.1-or-later), and its `SndDrv.dll` carries [minimp3](https://github.com/lieff/minimp3) (CC0); what is whose, and where the source is, is in [`LICENSE_NOTES.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/LICENSE_NOTES.md).

## Testing

The game is a 32-bit Windows program. It is tested on Linux with Wine; Windows and the Mac have had less testing (the Mac installer has been run on Linux, not yet on a Mac). Please report problems in the [issues](https://github.com/{{REPO}}/issues).
