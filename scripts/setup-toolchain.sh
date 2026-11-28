#!/usr/bin/env bash
#
# Install the exact MIPS cross toolchain used for this project.
#
# The toolchain is distributed as a GitHub release asset of this repository:
#   toolchain-mips_mips32-nomips16-glibc-gcc11.2.0.tar.xz
#
# Usage:
#   ./scripts/setup-toolchain.sh                 # download from the release
#   ./scripts/setup-toolchain.sh --file FILE     # install a local tarball
#   ./scripts/setup-toolchain.sh --url URL       # install from a custom URL
#   TOOLCHAIN_DIR=/opt/tc ./scripts/setup-toolchain.sh
#
# Environment:
#   TOOLCHAIN_DIR    install directory (default: <repo>/toolchain)
#   TOOLCHAIN_URL    download URL override
#   TOOLCHAIN_SHA256 expected SHA-256 (empty = skip verification)
#
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
REPO="baalwy2009/bismarck-preloader"
RELEASE_TAG="toolchain-v1"
ASSET="toolchain-mips_mips32-nomips16-glibc-gcc11.2.0.tar.xz"
DEST="${TOOLCHAIN_DIR:-$ROOT/toolchain}"
URL="${TOOLCHAIN_URL:-https://github.com/$REPO/releases/download/$RELEASE_TAG/$ASSET}"
SHA256="${TOOLCHAIN_SHA256:-4060e8f75a0ac5866b5c7612468da8ca925b2f0e4b96c5970aeae46628324738}"
GCC="$DEST/bin/mips-openwrt-linux-gnu-gcc"

SOURCE_FILE=""
while [ $# -gt 0 ]; do
	case "$1" in
		--file) SOURCE_FILE="${2:?missing value for --file}"; shift 2 ;;
		--url) URL="${2:?missing value for --url}"; shift 2 ;;
		--dir) DEST="${2:?missing value for --dir}"; GCC="$DEST/bin/mips-openwrt-linux-gnu-gcc"; shift 2 ;;
		-h|--help) sed -n '2,22p' "$0"; exit 0 ;;
		*) echo "unknown argument: $1" >&2; exit 2 ;;
	esac
done

if [ -x "$GCC" ]; then
	echo "Toolchain already installed: $GCC"
	"$GCC" --version | head -1
	exit 0
fi

mkdir -p "$DEST"
TMP="$(mktemp "${TMPDIR:-/tmp}/bismarck-toolchain.XXXXXX.tar.xz")"
trap 'rm -f "$TMP"' EXIT

if [ -n "$SOURCE_FILE" ]; then
	[ -f "$SOURCE_FILE" ] || { echo "file not found: $SOURCE_FILE" >&2; exit 1; }
	echo "Using local archive: $SOURCE_FILE"
	cp -f "$SOURCE_FILE" "$TMP"
else
	echo "Downloading: $URL"
	if ! curl -fL --retry 3 --connect-timeout 20 -o "$TMP" "$URL"; then
		cat >&2 <<EOF

ERROR: could not download the toolchain.

Options:
  1. Download the release asset manually:
       $URL
     then run:
       $0 --file /path/to/$ASSET
  2. Use a toolchain you already have:
       CROSS_COMPILE=/path/to/bin/mips-openwrt-linux-gnu- make ...
  3. Create the archive from an existing OpenWrt toolchain:
       ./scripts/package-toolchain.sh /path/to/toolchain
EOF
		exit 1
	fi
fi

if [ -n "$SHA256" ]; then
	echo "$SHA256  $TMP" | sha256sum -c -
fi

echo "Extracting into $DEST ..."
tar -xf "$TMP" -C "$DEST"

if [ ! -x "$GCC" ]; then
	echo "ERROR: $GCC not found after extraction" >&2
	exit 1
fi

echo "Toolchain installed:"
"$GCC" --version | head -1
