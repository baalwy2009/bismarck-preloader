#!/usr/bin/env bash
#
# Build the complete bootloader image (preloader + U-Boot) for LG GAPD-7500R.
#
# Usage:
#   ./scripts/build.sh
#   JOBS=8 ./scripts/build.sh
#   CROSS_COMPILE=/opt/toolchain/bin/mips-openwrt-linux-gnu- ./scripts/build.sh
#
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

JOBS="${JOBS:-$(nproc)}"

if [ -z "${CROSS_COMPILE:-}" ] && [ ! -x "$ROOT/toolchain/bin/mips-openwrt-linux-gnu-gcc" ]; then
	cat >&2 <<EOF
ERROR: cross toolchain not found.

Run:
  ./scripts/setup-toolchain.sh
or point CROSS_COMPILE at an existing toolchain:
  CROSS_COMPILE=/path/to/bin/mips-openwrt-linux-gnu- ./scripts/build.sh
EOF
	exit 1
fi

echo "==> Preconfiguring project Phoebus_spi_nand_demo"
make preconfig_Phoebus_spi_nand_demo

echo "==> Building U-Boot 2020.01"
make -C uboot_v2020.01 olddefconfig
make -C uboot_v2020.01 -j"$JOBS"
make -C uboot_v2020.01 u-boot.pimg

echo "==> Building preloader and encoding bootloader image"
make all

echo
echo "Build finished:"
ls -l release/plr.img uboot_v2020.01/u-boot.bin uboot_v2020.01/u-boot.pimg release/encode_uboot.img
sha256sum release/encode_uboot.img
