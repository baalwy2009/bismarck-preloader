#!/usr/bin/env bash
#
# Package an OpenWrt MIPS toolchain into the archive expected by
# scripts/setup-toolchain.sh.
#
# Usage:
#   ./scripts/package-toolchain.sh /path/to/toolchain [OUTPUT.tar.xz]
#
# The source must contain bin/mips-openwrt-linux-gnu-gcc (OpenWrt GCC 11.2.0
# glibc toolchain). The "initial" subdirectory (GCC bootstrap copy) is not
# needed to build and is excluded, which keeps the archive around 250 MB
# instead of ~1.5 GB.
#
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SRC="${1:-${TOOLCHAIN_SOURCE:-}}"
OUT="${2:-$ROOT/dist/toolchain-mips_mips32-nomips16-glibc-gcc11.2.0.tar.xz}"

if [ -z "$SRC" ]; then
	echo "usage: $0 /path/to/toolchain [OUTPUT.tar.xz]" >&2
	echo "   or: TOOLCHAIN_SOURCE=/path/to/toolchain $0" >&2
	exit 2
fi

[ -x "$SRC/bin/mips-openwrt-linux-gnu-gcc" ] || {
	echo "not a toolchain directory (missing bin/mips-openwrt-linux-gnu-gcc): $SRC" >&2
	exit 1
}

mkdir -p "$(dirname "$OUT")"
echo "Packaging $SRC -> $OUT"
tar -C "$SRC" --exclude=./initial -cJf "$OUT" .

echo
ls -lh "$OUT"
sha256sum "$OUT"
