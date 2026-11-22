# Sourced by build/all.sh, build/reference.sh and the Makefile: the retail
# game the build takes its data from -- Contract J.A.C.K. (Europe) with the
# English 1.1 update, its last, installed from your own images of its two
# discs and your copy of the update by build/discs.py -- and whether it is
# the right one. Its layout, for ext/tools/retailextract.py, is
# build/retail.py.
#
# RETAIL_RELEASE   the name of the install directory
# CJACKSRC_RETAIL  where it is installed: out/retail/contract-jack-eu-1.1 by
#                  default (build/variant.sh and build/env.sh's release tree
#                  set it to the checkout's, for their trees)
# retail_dir       prints out/retail/contract-jack-eu-1.1, if it is installed
# retail_install   installs the release from the disc images and the update
#                  in isos/ (or $CJACKSRC_ISOS), unless it is installed
#                  already from the same build/retail-files.txt (`make
#                  retail` runs it; every build does)
# retail_verify    checks every installed file against
#                  build/retail-files.txt (the Makefile runs it before every
#                  build; CJACKSRC_SKIP_RETAIL_CHECK=1 skips it)
RETAIL_RELEASE=contract-jack-eu-1.1

retail_repo() { (cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); }

retail_root() { echo "${CJACKSRC_RETAIL:-$(retail_repo)/out/retail/$RETAIL_RELEASE}"; }

retail_dir() {
    local d
    d="$(retail_root)"
    if [ -f "$d/.retail-files" ] && [ -f "$d/Lithtech.exe" ] && [ -f "$d/Update_v1x1.rez" ]; then
        echo "$d"; return 0
    fi
    echo "error: the retail game is not installed in $d" >&2
    echo "       run make retail (it needs your two disc images and the 1.1 update in isos/: see docs/BUILDING.md)" >&2
    return 1
}

retail_install() {
    local d list
    d="$(retail_root)"
    list="$(retail_repo)/build/retail-files.txt"
    if [ -f "$d/.retail-files" ] && cmp -s "$d/.retail-files" "$list"; then
        return 0
    fi
    echo "== installing $RETAIL_RELEASE from your disc images and update (build/discs.py, once)"
    python3 "$(retail_repo)/build/discs.py" install "$d"
}

retail_verify() {
    local d
    d="$(retail_dir)" || return 1
    [ "${CJACKSRC_SKIP_RETAIL_CHECK:-0}" = 1 ] && return 0
    # a stamp skips re-hashing 1.6 GB on every build while the files are unchanged
    local stamp key
    stamp="$(retail_repo)/out/.retail-verified"
    key="$( { cat "$(retail_repo)/build/retail-files.txt";
              cd "$d" && find . -type f -printf '%p %s %T@\n' | sort; } | sha256sum | cut -d' ' -f1)"
    if [ -f "$stamp" ] && [ "$(cat "$stamp")" = "$key" ]; then
        return 0
    fi
    echo "== checking $d against build/retail-files.txt"
    if ! python3 "$(retail_repo)/build/discs.py" verify "$d"; then
        echo "error: the installed $RETAIL_RELEASE does not match build/retail-files.txt." >&2
        echo "       Install it again: rm -rf $d && make retail" >&2
        return 1
    fi
    mkdir -p "$(dirname "$stamp")" && echo "$key" > "$stamp"
}
