# Contract J.A.C.K., built from source.
#
#   make          build the game into out/cjack-legacy-release/ (and its -private / -public .tar.gz)
#   make modern   the game with CJACKSRC_MODERN, in out/cjack-modern-release/
#   make progress how much of the build is byte-identical to the retail game;
#                 fails if a function recorded as identical stops matching
#   make ci       the CI build and check, without the retail game
#   make help     everything else
#
# Needs only docker on the host, the submodules (`git submodule update
# --init`): the compilers, ext/toolchains/ (ext/toolchains/README.md);
# ext/tools/, the reconstruction tools; ext/lithtools/, whose lithrez packs
# assets/rez/ into cjacksrc.rez -- and your own images of the two European
# discs and your copy of the English 1.1 update, in isos/ (or
# CJACKSRC_ISOS=<dir>), from which `make retail`, which every build runs
# first, installs the retail game once (build/discs.py). `make modern` also
# needs the ext/ffmpeg submodule (FFmpeg, pinned to a release), which its
# Bink player is built on (build/ext.sh). Every step runs in a throwaway
# container of the image docker/Dockerfile describes, with this checkout
# mounted at /repo, as you.

IMAGE     ?= cjacksrc-build
CONTAINER ?= cjacksrc-build
# Parallel compile jobs inside the build (build/build.mk); empty: one per CPU
JOBS ?=
# The game directory `make test` plays: the release build's, or a variant's
# (make test TEST_GAME=out/cjack-modern-release; build/variant.sh), and the
# input script (ext/tools/playtest-*.txt; empty: no input, the main menu)
TEST_GAME ?= out/cjack-legacy-release
TEST_SCRIPT ?=
TEST_WORLD ?= -
TEST_NAME = $(if $(filter out/cjack-legacy-release,$(TEST_GAME:%/=%)),test,test-$(notdir $(TEST_GAME:%/=%)))

# Your disc images and update, if they are not in isos/: CJACKSRC_ISOS=<directory>
# (mounted read-only). NODISCS=1: build without the retail game, any variant
# (`make ci`; build/all.sh): into out/<name>-nodiscs/, which does not play,
# and out/<name>-public.tar.gz, which installs from your disc images.
CJACKSRC_ISOS ?=
NODISCS ?=
ISO_MOUNT := $(if $(CJACKSRC_ISOS),-v $(abspath $(CJACKSRC_ISOS)):/isos:ro -e CJACKSRC_ISOS=/isos)

DOCKER_RUN = docker run --rm --init --name $(CONTAINER) \
	-u $(shell id -u):$(shell id -g) -e HOME=/tmp/home $(if $(JOBS),-e CJACKSRC_JOBS=$(JOBS)) \
	$(if $(CJACKSRC_ARCHIVES),-e CJACKSRC_ARCHIVES="$(CJACKSRC_ARCHIVES)") \
	$(if $(filter 1,$(NODISCS)),-e CJACKSRC_NODISCS=1) \
	-v $(CURDIR):/repo -w /repo $(ISO_MOUNT) $(IMAGE)

TOOLCHAIN_FILES = ext/toolchains/msvc-7.10-3077/bin/cl.exe ext/toolchains/dxsdk-8.1/include/d3d8.h

.PHONY: all game debug modern modern-debug image retail retail-ranges art art-check ci progress-ci \
	check-tools check-lithtools check-ext check-toolchain \
	test mptest campaign control reference progress progress-update shell clean distclean help

all: game

help:
	@echo "make            build everything into out/cjack-legacy-release/ and its .tar.gz archives"
	@echo "make debug      the game with symbols and CJACKSRC_DEBUG logging, in out/cjack-legacy-debug/"
	@echo "make modern     the game with CJACKSRC_MODERN, in out/cjack-modern-release/"
	@echo "make modern-debug  both, in out/cjack-modern-debug/"
	@echo "                (none of these is ever scored)"
	@echo "make test       run out/cjack-legacy-release/ under Xvfb and Wine to its main menu"
	@echo "                (build/playtest.sh; TEST_WORLD=<world>, TEST_SCRIPT=<script>,"
	@echo "                TEST_GAME=out/cjack-modern-release; results in out/play/test*/)"
	@echo "make campaign   every single-player world in turn, played a minute, saved and loaded"
	@echo "                (build/campaign.sh; CAMPAIGN_WORLDS=, CAMPAIGN_CONTROL=cjack-control)"
	@echo "make control    out/cjack-control/: retail's game with our engine, the control"
	@echo "make mptest     the dedicated server hosts a deathmatch game and a client joins it,"
	@echo "                under Xvfb and Wine (build/mptest.sh; out/play/*-mp/)"
	@echo "make progress   score the build against the retail binaries; fails if a"
	@echo "                function recorded in progress/identical.txt stops matching"
	@echo "make progress-update  record the score in progress/ and its README.md, and the"
	@echo "                hashes make progress-ci checks against in progress/hashes/"
	@echo "make progress-ci  the check without the retail game: the build against"
	@echo "                progress/hashes/ (finds no new matches)"
	@echo "make ci         what CI runs: make NODISCS=1 (the legacy release build without"
	@echo "                the retail game: no game data), then make progress-ci"
	@echo "make reference  extract the retail binaries and their function tables into out/reference/"
	@echo "make retail     install the retail game and its 1.1 update from your two disc"
	@echo "                images and the update in isos/ (once; every build runs it), and check it"
	@echo "make retail-ranges  write build/retail-ranges.txt from the retail game: the zeroed"
	@echo "                DLLs inside its archives (for the public archive's install scripts)"
	@echo "make art        write the retail art the launcher and the server are compiled"
	@echo "                with into assets/art/ again, from the retail binaries"
	@echo "make art-check  check that assets/art/ and assets/rez/ are the retail game's"
	@echo "                (every build with the retail game also does this)"
	@echo "make shell      a shell in the build container (build/*.sh, ext/tools/ work there)"
	@echo "make image      (re)build the docker image $(IMAGE)"
	@echo "make clean      remove out/ and every build output in the source tree"
	@echo "make distclean  clean, and remove the docker image too"
	@echo
	@echo "Variables: JOBS=<n> (parallel compiles; default one per CPU)"
	@echo "           CJACKSRC_ARCHIVES=\"private public\" (the archives build/package.sh writes)"
	@echo "           CJACKSRC_ISOS=<dir> (your disc images and update, if not in isos/), NODISCS=1"
	@echo "           (without them: out/<name>-nodiscs/, which does not play, and out/<name>-public.tar.gz)"
	@echo "           IMAGE_BUILD=0 (use the docker image as it is, as CI does)"
	@echo "           COMPLETE=1, COVERED=1, ACCEPT_LOSSES=1 (progress/README.md)"

game: check-toolchain check-lithtools retail
	$(DOCKER_RUN) bash build/all.sh

debug: check-toolchain check-lithtools retail
	$(DOCKER_RUN) bash build/variant.sh $@

# the modern build also builds its Bink player on FFmpeg from ext/
# (build/ext.sh)
modern modern-debug: check-toolchain check-lithtools check-ext retail
	$(DOCKER_RUN) bash build/variant.sh $@

# IMAGE_BUILD=0: use $(IMAGE) as it is (CI builds it with a layer cache
# first, .github/workflows/ci.yml).
IMAGE_BUILD ?= 1
image:
ifeq ($(IMAGE_BUILD),0)
	@docker image inspect $(IMAGE) >/dev/null 2>&1 || \
	  { echo "error: IMAGE_BUILD=0, but there is no docker image $(IMAGE)" >&2; exit 1; }
else
	@docker build -q -t $(IMAGE) docker/ >/dev/null || \
	  { echo "error: could not build the docker image (docker/Dockerfile)" >&2; exit 1; }
endif
	@echo "== docker image $(IMAGE) ready"

# The retail game the build takes its data from (build/retail.sh): installed
# from your disc images and update (isos/, or CJACKSRC_ISOS) by
# build/discs.py the first time, checked against build/retail-files.txt every
# time. Nothing with NODISCS=1.
retail: check-tools image
ifeq ($(NODISCS),1)
	@echo "== NODISCS=1: no retail game (the build has no game data; its art is assets/art/)"
else
	@$(DOCKER_RUN) bash -c 'source build/retail.sh && retail_install && retail_verify'
endif

reference: retail
	$(DOCKER_RUN) bash build/reference.sh

# build/retail-ranges.txt, written again from the retail game
# (build/retailextract.py ranges): only needed when what the build takes
# out of the retail game changes; every build with it checks the list
retail-ranges: check-tools retail
	$(DOCKER_RUN) bash -c 'source build/retail.sh && python3 build/retailextract.py ranges write "$$(retail_dir)"'

# The retail art the launcher and the server are compiled with, committed in
# assets/art/: written again from the retail binaries' resources, or checked
# against them, with assets/rez/ against the retail Update_v1x1.rez
# (build/appres.py, build/retailextract.py; every build with the retail game
# checks them)
art: check-tools retail
	$(DOCKER_RUN) bash -c 'source build/retail.sh && python3 build/appres.py write "$$(retail_dir)"'

art-check: check-tools retail
	$(DOCKER_RUN) bash -c 'source build/retail.sh && python3 build/appres.py check "$$(retail_dir)" && python3 build/retailextract.py assets check "$$(retail_dir)"'

check-tools:
	@[ -f ext/tools/progress.py ] || { echo "error: ext/tools/ is empty -- the reconstruction tools are the ext/tools/ submodule: run git submodule update --init" >&2; exit 1; }

check-lithtools:
	@[ -f ext/lithtools/tools/lithrez/CMakeLists.txt ] || { echo "error: ext/lithtools/ is empty -- lithrez, which packs assets/ into cjacksrc.rez, is the lithtools submodule's: run git submodule update --init ext/lithtools" >&2; exit 1; }

check-ext:
	@[ -f ext/ffmpeg/LICENSE.md ] || { echo "error: ext/ffmpeg is empty -- the modern build's Bink player is built on the ext/ffmpeg submodule: run git submodule update --init ext/ffmpeg" >&2; exit 1; }

check-toolchain:
	@for f in $(TOOLCHAIN_FILES); do \
	  [ -f "$$f" ] || { echo "error: $$f is missing -- the compilers are the ext/toolchains/ submodule: run git submodule update --init (see ext/toolchains/README.md)" >&2; exit 1; }; \
	done

test: image
	@[ -f $(TEST_GAME)/Lithtech.exe ] || { echo "error: no $(TEST_GAME)/ -- build it first (make, or make debug/modern/modern-debug)" >&2; exit 1; }
	$(DOCKER_RUN) env PLAYTEST_NAME=$(TEST_NAME) $(if $(TEST_SCRIPT),PLAYTEST_SCRIPT=$(TEST_SCRIPT)) bash build/playtest.sh $(TEST_GAME) '$(TEST_WORLD)' $(if $(TEST_SCRIPT),5,60)

mptest: image
	@[ -f $(TEST_GAME)/ContractJackServer.exe ] || { echo "error: no $(TEST_GAME)/ -- build it first" >&2; exit 1; }
	$(DOCKER_RUN) env MPTEST_TYPE=$(or $(MPTEST_TYPE),dm) $(if $(MPTEST_CDKEY),MPTEST_CDKEY=$(MPTEST_CDKEY)) bash build/mptest.sh $(TEST_GAME)

# The single-player campaign level by level (build/campaign.sh): every world,
# or CAMPAIGN_WORLDS="M01S01 M04S02 ..."; CAMPAIGN_CONTROL=cjack-control
# compares each world's shots with the control's run of it.
campaign: image
	@[ -f $(TEST_GAME)/Lithtech.exe ] || { echo "error: no $(TEST_GAME)/ -- build it first" >&2; exit 1; }
	$(DOCKER_RUN) env CAMPAIGN_CONTROL=$(CAMPAIGN_CONTROL) bash build/campaign.sh $(TEST_GAME) $(CAMPAIGN_WORLDS)

# The control for the runtime tests (build/control.sh): retail's game with
# our engine, in out/cjack-control/ (TEST_GAME=out/cjack-control).
control:
	@bash build/control.sh

# what ext/tools/evidence.py cannot ask git for in the container (the build
# image has no git)
EVIDENCE_ENV = EVIDENCE_REVISION=$(shell git rev-parse HEAD 2>/dev/null) \
	EVIDENCE_MODIFIED=$(shell git status --porcelain --untracked-files=no 2>/dev/null | wc -l) \
	EVIDENCE_SUBMODULES="$(shell git submodule status 2>/dev/null | sed 's/^ *//' | tr '\n' ';')"

progress: retail
	$(DOCKER_RUN) env COMPLETE=$(COMPLETE) COVERED=$(COVERED) $(EVIDENCE_ENV) bash build/progress.sh check

progress-update: retail
	$(DOCKER_RUN) env ACCEPT_LOSSES=$(ACCEPT_LOSSES) $(EVIDENCE_ENV) bash build/progress.sh update

# Without the retail game: the build against progress/hashes/ (build/progress.sh ci)
progress-ci: check-tools image
	$(DOCKER_RUN) bash build/progress.sh ci

# What CI runs (.github/workflows/ci.yml): the legacy release
# build without the retail game, then the check without it
ci:
	$(MAKE) --no-print-directory NODISCS=1 game
	$(MAKE) --no-print-directory progress-ci

shell: image
	docker run --rm -it --init --name $(CONTAINER)-shell \
	  -u $(shell id -u):$(shell id -g) -e HOME=/tmp/home \
	  -v $(CURDIR):/repo -w /repo $(ISO_MOUNT) $(IMAGE) bash

# (out/retail/, the installed retail game, goes too: the next build installs
# it again from your disc images)
clean:
	rm -rf out .wine .build
	find src -depth -type d \( -name built -o -name Built \) -exec rm -rf {} +

distclean: clean
	-docker rmi $(IMAGE)
