# Bismarck Preloader / Bootloader — LG GAPD-7500R

بوت لودر (Preloader + U-Boot 2020.01) لجهاز **LG GAPD-7500R** المبني على شريحة
**Realtek RTL8198D-VG2** مع ذاكرة NAND بحجم 128 ميجابايت (صفحة 2K + OOB 64 بايت).

> ⚠️ التفليش يكتب في أول 768 كيلوبايت من الفلاش (منطقة `boot`). احتفظ بنسخة كاملة
> من الفلاش الأصلي قبل أي عملية، ولا تقطع الطاقة أثناء الكتابة.

## ما الذي يضيفه هذا الإصدار؟

- `krvalid` لإدارة/فحص CRC لصورتي الـ firmware (`ubidev_fw0/1`) كما في البوت الأصلي.
- أمر `tftpput` (رفع الملفات من الجهاز إلى سيرفر TFTP) — غير موجود في بوت LG الأصلي.
- أمر `gpio` لاختبار منافذ RTL8198D الـ96 (`status`, `status -a`, `dump`, `input`, `set`, `clear`, `toggle`, `dir`, `get`, `en`).
- `CONFIG_ENV_SIZE=0x20000` مطابق للبيئة الأصلية، مع الحفاظ على بيئة LG
  (`sw_commit`, `sw_tryactive`, `fl_*`, `mtdparts`) بدل استبدالها.
- صورة جاهزة للتفليش: `images/encode_uboot.img` (811,008 بايت = 384 صفحة × 2112).

## بناء سريع

```bash
# 1) ثبّت المترجم المطابق (يُنزّل من GitHub Release أو من ملف محلي)
./scripts/setup-toolchain.sh
#    أو: ./scripts/setup-toolchain.sh --file dist/toolchain-mips_mips32-nomips16-glibc-gcc11.2.0.tar.xz

# 2) ابنِ كل شيء
./scripts/build.sh

# الناتج النهائي
ls -l release/encode_uboot.img
```

إن كان لديك مترجم MIPS 32-bit glibc جاهز:

```bash
CROSS_COMPILE=/path/to/bin/mips-openwrt-linux-gnu- ./scripts/build.sh
```

## التفليش باختصار (من U-Boot الأصلي عبر TFTP)

```text
setenv ipaddr 192.168.123.254
setenv serverip 192.168.123.40
tftp 0x81c80000 encode_uboot.img
nand erase 0x0 0xc0000
nand write.raw 0x81c80000 0x0 0x180
reset
```

أو باستخدام أمر `upb` الموجود في بيئة الجهاز:

```text
setenv serverip 192.168.123.40
run upb
reset
```

## الكتيّب الكامل

- [دليل البناء والتفليش (عربي)](docs/BUILD_AND_FLASH_AR.md)
- الصور الجاهزة وتواقيعها: `images/` و `images/SHA256SUMS`
- إعدادات U-Boot المستخدمة: `uboot_v2020.01/.config`
- البيئة الافتراضية: `uboot_v2020.01/board/realtek/Phoebus_demo/UBOOT-2020-SNAF-DEFAULT_ENV_FILE`

## English summary

Bootloader for the LG GAPD-7500R (RTL8198D-VG2, 128 MiB SPI-NAND). It adds the
stock `krvalid` command, `tftpput`, and a board-level `gpio` debug command for
the 96 RTL8198D pins. It keeps the vendor environment layout
(`CONFIG_ENV_SIZE=0x20000`) and produces a ready-to-flash 811,008-byte image.
Run `./scripts/setup-toolchain.sh` then `./scripts/build.sh`. Flashing and
recovery instructions are in [docs/BUILD_AND_FLASH_AR.md](docs/BUILD_AND_FLASH_AR.md).
