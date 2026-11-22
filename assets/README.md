# The retail data in this repository

This directory holds the only retail data in the repository. Everything
else of the retail game comes from the player's own discs. All of it is
Monolith's and the publisher's, as the rest of the game's data is
(`docs/LICENSE_NOTES.md`). The files are unchanged (`.gitattributes` keeps
git from converting their line endings). A build with the retail game
checks both directories against it (`make art-check`; build/all.sh step
2b).

## `rez/`: the 1.1 update's data

What the free English 1.1 update for *Contract J.A.C.K.*
(`contractjack_update_en_10_11.exe`, SHA-256
`7511a4a731a5d4eae31c669522c2a97ce1c73c5f72ef832f3db77cb51ef992b6`, as it
was published for download; its readme is dated October 30, 2003) adds to
the game, other than code. It ships with this project's releases, so
installing needs only the player's two discs.

- `assets/rez/`: the contents of the update's `Update_v1x1.rez` (SHA-256
  `d8fb90293de3d21b2a03fa373b70b4a79129c6198429fadbb2cdac6bf7bc4280`), as
  its archive has them, less the three game binaries (`CSHELL.DLL`,
  `OBJECT.LTO`, `CRES.DLL`), which this project builds from source: 4
  files -- the attribute files `FX.TXT` and `LAYOUT.TXT`, and the
  multiplayer menu's GameSpy button (`GAMESPYPB.SPR` and its texture).
  `build/all.sh` packs them into the game directory's `cjacksrc.rez` with
  lithtools' `lithrez` (`build/lithrez.sh`), with a fixed time
  (1067472000, the 1.1 readme's date) so that every build makes the same
  bytes. The game loads it where the update's installer put its archive:
  after the discs' archives, before `custom/` (`build/cjackcmds.sh`).

The rest of the update -- its engine, launcher, dedicated server and
GameSpy library, and its two readmes -- is either built from source here
or not needed; the settings and default profile the game starts from come
from the discs, which the update does not change. The files were taken out
of the update's `Update_v1x1.rez` (as `build/discs.py` installs it in
`out/retail/contract-jack-eu-1.1/`). `build/retailextract.py assets check`
compares each file with the entry of the same path in that archive.

## `art/`: the launcher's and the dedicated server's art

The art that the retail launcher and dedicated server of the 1.1 update
(`ContractJack.exe`, `ContractJackServer.exe`) carry in their resources,
as the files their resource scripts compile (`build/appres.py`):

- `art/Launcher/`: the launcher's backgrounds and buttons (76 bitmaps),
  its sounds (8 waves), its icon and its cursor.
- `art/ServerApp/`: the dedicated server's splash bitmap and its two
  icons.

92 files, 5.9 MB. Our `ContractJack.exe` (and the modern build's
`ContractJackLauncher.exe`) and `ContractJackServer.exe` are compiled with
them, as the retail programs are: compiled again, each resource is the
retail one byte for byte. The build copies them into
`src/Game/built/retail/`, where the resource scripts include them from
(`build/appres.py install`, in `build/compile.sh`). They are committed so
that a build without the retail game (`make NODISCS=1`, the CI build) makes
the same binaries as a build with it. `make art` writes them again out of
the retail images (`build/appres.py write`); `make art-check` compares.
