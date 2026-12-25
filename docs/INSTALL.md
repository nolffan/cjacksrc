# Installing and playing

This guide is for players. It tells you how to go from a release download
to a game that runs. To build the game from source, see the "Building"
section of [`README.md`](../README.md#building) and
[`BUILDING.md`](BUILDING.md).

## What to download

Each release has these archives. Their names contain the version of the
release (for example, `v0.1.0-alpha`):

| Archive | What it is |
|---|---|
| `cjacksrc-<version>.tar.gz` | **This is the one you want.** *Contract J.A.C.K.* 1.1, built from source. This is the modern build, with its fixes and new features ([`MODERN.md`](MODERN.md)). |
| `cjacksrc-debug-<version>.tar.gz` | The same build, with debug information. Use it when you report a bug. |

The legacy build is the game as it was in 2003, with its bugs. We keep it
for the archive. The releases do not include it. To get it, build it
(README.md, "Building").

**No game data from the discs is included.** The archive contains the
data of the free English 1.1 update (`cjacksrc.rez`), which was a free
public download. Each archive has an installer for each platform. The
installer copies the rest of the data of the game from your own disc
images, and it checks each file that it writes. The installer reads the
images. It does not run a program from them. If you do not have the
images that the installer expects, you can copy the files from an
installed game (see [Manual install](#manual-install)).

**Each release is the full game, not a patch.** For a first
installation, unpack the archive into a new, empty directory. Then run the
installer.

**To upgrade, unpack the new release over your installed game.** Use the
same build (legacy or modern) as the installed game. Each archive holds
one directory with the name of its release. Put the files that are in
that directory into the directory of the installed game. On Linux, do
this command:

```sh
tar xzf cjacksrc-<version>.tar.gz --strip-components=1 -C /path/to/installed/game
```

On Windows or a Mac, unpack the archive. Then copy the files in its
directory into the folder of the installed game, and replace the files
that are there. Do not run the installer with your disc images again. The
release replaces all of our files, and the files from your discs stay.
Your saved games (`Save/`), your profiles (`Profiles/`) and your settings
also stay. Then check the files from your discs with the `--verify`
option of the installer (see
[Checking the installation](#checking-the-installation)):

```sh
./linux-install.sh --verify          # Linux
./mac-install.command --verify       # Mac, in Terminal
windows-install.bat --verify         # Windows, in a command prompt
```

## What you need

- **Your images of the two discs** of *Contract J.A.C.K.*. Both must be
  from the European release, or both from the USA release. These are the
  images that the installer expects (the redump dumps of the discs):

  | Disc | Europe | USA |
  |---|---|---|
  | Disc 1 | `Contract J.A.C.K. (Europe) (Disc 1)`, redump ID 69798 | `Contract J.A.C.K. (USA) (Disc 1)`, redump ID 12075 |
  | Disc 2 | `Contract J.A.C.K. (Europe) (Disc 2)`, redump ID 69799 | `Contract J.A.C.K. (USA) (Disc 2)`, redump ID 12076 |

  An image can be:

  - a plain `.iso` (2048-byte sectors);
  - a raw `.bin` (2352-byte sectors), or its `.cue`;
  - a `.zip` that holds the `.bin`.

  The installer first converts a `.bin` or a `.zip` to a temporary `.iso`
  in the game directory. This needs up to 0.7 GB of free space for each
  disc. The installer removes the temporary file at the end.

  The installer identifies each image by its size and its SHA-256. Thus,
  it accepts only these four images. For other editions and other copies
  of the discs, see [Manual install](#manual-install).

  The two releases give the same files. You do not need the 1.1 update:
  the archive contains its data.

- **On Linux:** Wine with 32-bit support, or Proton (Steam). The installer
  needs `bash`, `python3`, `sha256sum`, `stat` and `sed`. A Steam Deck has
  all of them. (`--prepare` needs `python3`, and `--verify` needs
  `sha256sum`.)
- **On Windows:** nothing more. The game is a 32-bit Windows program. The
  installer uses the PowerShell that each Windows 10 and 11 has.
- **On a Mac:** CrossOver, or a different Wine for macOS, to run the
  game. The installer needs nothing more. It is a Perl script, and each
  Mac has Perl.

## Linux

1. Unpack the archive:

   ```sh
   tar xzf cjacksrc-v0.1.0-alpha.tar.gz    # the version that you downloaded
   cd cjacksrc-v0.1.0-alpha
   ```

2. Install the data of the game from your disc images, in any order:

   ```sh
   ./linux-install.sh /path/to/disc1.zip /path/to/disc2.zip
   ```

   If you do not give the images, the installer looks for them in the game
   directory and in the directory above it. You can run it again. It
   checks the files that are already in place and keeps them. At the end,
   it prepares the files (`--prepare`) and checks them (`--verify`). It
   shows each file as `OK`, and then "all the retail files are correct".

3. Play:

   ```sh
   ./linux-run.sh
   ```

   The script uses its own Wine prefix, `~/.wine-cjack`. It makes the
   prefix on the first start. Thus, your own prefix does not change. To
   use a different prefix, set `WINEPREFIX`. `./linux-run.sh --help`
   shows the options. `./linux-server.sh` starts a dedicated server. With
   no display, it uses `xvfb-run`.

In the modern build, `ContractJack.exe` (and `linux-run.sh`) starts the
game immediately with the saved settings of the launcher. It waits until
the game stops. Thus, the Steam overlay and Steam Remote Play continue to
work. To open the launcher, run `ContractJackLauncher.exe` in the same
Wine prefix. The modern build needs no codec and no winetricks step: it
decodes the speech of the characters (MP3) itself, and it plays the intro
movies with its own Bink player.

In the modern build, the Internet server list uses 333networks
(333networks.com), a community master server. To let other players join
your public server, open its UDP port (27888) in the firewall and forward
it in the router. A server that is "LAN only" is not on the list. The
modern build does not find Internet games of the legacy build.

The legacy build has the retail launcher. It reads the registry values
that the retail installer wrote. `linux-run.sh` writes these values into
its Wine prefix. The legacy build
plays the movies with RAD's Bink, which stops under some Wine setups.
Thus, `linux-run.sh` turns the movies off (`+DisableMovies 1`). Under
Wine, the speech of the legacy build needs the Fraunhofer MP3 codec,
because the codec of Wine (`winemp3.acm`) does not play the streamed
lines correctly. `linux-run.sh` installs the codec into the prefix of the
legacy build on the first start (`winetricks l3codecx`). For a different
Wine prefix or a CrossOver bottle, do `WINEPREFIX=<its folder> winetricks
l3codecx` one time. Windows has the codec already.

## Windows

1. Unpack the archive into a new, empty folder (7-Zip and the Explorer of
   Windows 11 both open `.tar.gz`). To upgrade, copy the files of its
   folder over the installed game, and do not do step 2 (see
   [What to download](#what-to-download)).
2. Drop the two disc images onto `windows-install.bat`. Or put them into
   the game folder (or the folder above it) and double-click it.
3. Start `ContractJack.exe`.

Windows had less testing than Linux. The programs are not signed. Thus,
SmartScreen can show a warning before the first start. If you find a
problem, please report it.

## Mac (CrossOver)

The game is a Windows program. On a Mac, it runs in CrossOver (or in a
different Wine). You install its data in macOS, with
`mac-install.command`.

1. Unpack the archive into a folder of its own: double-click it in
   Finder.
2. Put the two disc images into the game folder. Then double-click
   `mac-install.command`. It runs in a Terminal window, and it tells you
   when it is done.

   macOS can refuse to open the script, because you downloaded it and it
   is not signed. If this occurs, allow it in System Settings > Privacy &
   Security ("Open Anyway"). Or run it in Terminal. In Terminal, it can
   also take the images from a different folder:

   ```sh
   cd ~/Downloads/cjacksrc-v0.1.0-alpha    # the game folder
   ./mac-install.command /path/to/disc1.zip /path/to/disc2.zip
   ```

3. In CrossOver, make a new bottle (Windows 10). Use Run Command in the
   bottle, go to the game folder, and run `ContractJack.exe`.

We did not test the game in CrossOver yet. Please report how it works.

## Manual install

Use the manual install if you cannot use the installer with disc images.
For example:

- You have a different edition of the game (not the European or the USA
  discs above).
- You have the game installed already, from discs or from a different
  source, but you do not have the disc images.
- You have a different dump of the discs, which the installer does not
  identify.

In the manual install, you copy the retail files from an installed game
into the game directory yourself. Then the installer prepares them
(`--prepare`) and checks them (`--verify`). The result is the same as the
result of the installer with disc images.

1. Unpack the archive into a new, empty directory, as for the usual
   installation.
2. Copy each file of the tables below from your installed game into the
   game directory. The first column gives the path in the directory of the
   installed game. The second column gives the path in the game directory.
   You can copy the files or make hard links to them. `--prepare` does
   not change the files of your installed game: it writes a new copy of
   each archive that it changes.
   The 1.1 update does not change these files. Thus, an installation with
   or without the update is correct.

   The game writes `autoexec.cfg` again when it stops. If you played the
   installed game, its `autoexec.cfg` is not the shipped file, and
   `--verify` shows `autoexec.cfg.retail` as `DIFFERENT`. Copy
   `autoexec.cfg` from an installation that did not start the game.
3. Prepare the files. This writes zeros over the retail game DLLs inside
   `GameDLL.rez` and `Game.rez` (the game uses the DLLs built from
   source), and it makes `autoexec.cfg` and `Profiles/Default.prf` from
   the shipped settings. It finds the DLLs by name in the directory of each
   archive. A file that is prepared already does not change. Thus, you can
   do this step again.

   ```sh
   ./linux-install.sh --prepare          # Linux
   ./mac-install.command --prepare       # Mac, in Terminal
   windows-install.bat --prepare         # Windows, in a command prompt
   ```

4. Check the files:

   ```sh
   ./linux-install.sh --verify           # Linux
   ./mac-install.command --verify        # Mac, in Terminal
   windows-install.bat --verify          # Windows, in a command prompt
   ```

   `--verify` shows each file as `OK`, `MISSING` or `DIFFERENT`, and then
   a summary. If each file is `OK`, the installation is complete. Play as
   in the sections above.

If `--verify` shows `MISSING`, copy that file (step 2), and do steps 3 and
4 again. If `--verify` shows `DIFFERENT` after `--prepare`, the file is
not the file that this release expects. Your edition is not supported
(for example, a translated edition). Use the installer with the redump
images ([What you need](#what-you-need)).

The files of the game, from the directory of the installed game:

<!-- retail-files game -->
| Retail file (in the installed game) | Copy it to | Note |
|---|---|---|
| `autoexec.cfg` | `autoexec.cfg.retail` | `--prepare` makes `autoexec.cfg` from it |
| `Profiles/Default.prf` | `Default.prf.retail` | `--prepare` makes `Profiles/Default.prf` from it |
| `Engine.REZ` | `Engine.REZ` |  |
| `Game.rez` | `Game.rez` | `--prepare` zeroes `TEX/INDIA/SURFREYES.dlm` |
| `GameDLL.rez` | `GameDLL.rez` | `--prepare` zeroes `CLIENTFX.fxd`, `CRES.dll`, `CSHELL.dll`, `OBJECT.lto`, `SRES.dll` |
| `Movies/Jupiter.bik` | `Movies/Jupiter.bik` |  |
| `Movies/lithlogo.bik` | `Movies/lithlogo.bik` |  |
| `Movies/nvidia.bik` | `Movies/nvidia.bik` |  |
| `Movies/sierralogo.bik` | `Movies/sierralogo.bik` |  |
| `Movies/VUGlogo.bik` | `Movies/VUGlogo.bik` |  |
| `Sound.rez` | `Sound.rez` |  |
<!-- end retail-files game -->

The Microsoft C++ and MFC 7.1 runtime, from the same directory:

<!-- retail-files runtime -->
| Retail file (in the installed game) | Copy it to | Note |
|---|---|---|
| `MFC71.dll` | `MFC71.dll` |  |
| `msvcp71.dll` | `msvcp71.dll` |  |
| `msvcr71.dll` | `msvcr71.dll` |  |
<!-- end retail-files runtime -->

The installer of a legacy archive also needs RAD's Bink player (the
modern build replaces it with an open-source program):

<!-- retail-files legacy -->
| Retail file (in the installed game) | Copy it to | Note |
|---|---|---|
| `binkw32.dll` | `binkw32.dll` |  |
<!-- end retail-files legacy -->

`build/mkinstall.py` makes these tables from the same data as
`RETAIL.sha256`. Each build of the public archive compares them with this
file, and stops if they are different. To write them again, do
`python3 build/mkinstall.py <game directory> <output directory>
--write-doc`.

## Checking the installation

In the game directory, run the installer with `--verify` (see
[Manual install](#manual-install), step 4). It checks each retail file
against `RETAIL.sha256`.

You can also do the check with the usual tools. These files have the
standard `sha256sum` format:

```sh
sha256sum -c SHA256SUMS        # our files: the files of the archive
sha256sum -c RETAIL.sha256     # the files from your discs
```

On a Mac, use `shasum -a 256 -c` in place of `sha256sum -c`.

- `SHA256SUMS` lists each file of the archive (our files). It passes
  immediately after you unpack the archive.
- `RETAIL.sha256` lists the files from your discs that the game needs,
  after `--prepare`.
- The lists do not include the settings that the game writes again
  (`autoexec.cfg` and the profiles in `Profiles/`). The installer copies
  no text of the discs. Thus, `RETAIL.sha256` is correct for the European
  and the USA discs.

## Reporting problems

The game is a 32-bit Windows program. We test it on Linux with Wine.
Windows and the Mac had less testing. Please report problems on the
issues page of the project on GitHub. Tell us the release (or the nightly
commit) and the platform.
