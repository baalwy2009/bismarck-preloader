# دليل البناء والتفليش — LG GAPD-7500R

هذا الكتيّب يشرح بناء صورة البوت لودر من الصفر على سيرفر/حاسوب آخر، ثم تفليشها
على الجهاز. المشروع يحتوي على:

| المسار | الوصف |
|---|---|
| `src/`, `project/`, `util/` | كود الـ Preloader وأدوات التوليد |
| `uboot_v2020.01/` | شجرة U-Boot 2020.01 مع إضافات المشروع |
| `scripts/` | سكربتات تجهيز المترجم والبناء |
| `images/` | صورة جاهزة للتفليش + تواقيع SHA-256 |
| `uboot_v2020.01/.config` | إعدادات U-Boot المستخدمة |

## 1. الجهاز والذاكرة

- المعالج: Realtek **RTL8198D-VG2** (MIPS32 big-endian).
- الذاكرة: SPI-NAND، 128 MiB، صفحة 2048 بايت + OOB 64 بايت (2112 بايت/صفحة).
- تقسيمات الفلاش الأصلية:

```text
0x000000  boot          768K
0x0C0000  env           256K
0x100000  static_conf   256K
0x140000  env2          256K
0x180000  ubidev_fw0     38M
0x2780000 ubidev_fw1     38M
0x4D80000 ubidev_app     16M
0x5D80000 ubidev_app2    12M
0x6980000 ubidev_conf    12M
0x7580000 resv            8M
```

منطقة `env` تستخدم `CONFIG_ENV_SIZE=0x20000` (128K) رغم أن حجم التقسيم 256K،
وهذا مطابق للبوت الأصلي.

## 2. متطلبات السيرفر

Ubuntu 22.04/24.04 أو ما يعادلها:

```bash
sudo apt update
sudo apt install -y build-essential gcc g++ make bison flex bc \
                    libssl-dev xz-utils python3 git curl \
                    bsdextrautils tftpd-hpa
```

المترجم المطلوب: **MIPS 32-bit big-endian glibc**، وهو المترجم الذي بُني به
المشروع: `OpenWrt GCC 11.2.0`.

> يجب أن يكون أرشيف المترجم هو نفسه أو متوافقاً مع
> `mips-openwrt-linux-gnu-gcc` 11.2.0. استخدم المترجم المرفق بالمشروع لضمان
> أفضل توافق.

## 3. تجهيز المترجم (Toolchain)

### الطريقة 1: من GitHub Release (تلقائي)

```bash
./scripts/setup-toolchain.sh
```

يقوم السكربت بتنزيل:

```text
toolchain-mips_mips32-nomips16-glibc-gcc11.2.0.tar.xz
```

من الإصدار `toolchain-v1` في هذا المستودع، ثم يتحقق من SHA-256 ويفك الضغط إلى
مجلد `toolchain/` داخل المشروع. بعدها لا تحتاج أي إعداد إضافي.

### الطريقة 2: من ملف محلي

إذا كان الأرشيف موجوداً لديك (مثلاً `dist/toolchain-...tar.xz`):

```bash
./scripts/setup-toolchain.sh --file /path/to/toolchain-mips_mips32-nomips16-glibc-gcc11.2.0.tar.xz
```

أو إلى مسار مخصص:

```bash
./scripts/setup-toolchain.sh --file ./dist/toolchain-...tar.xz --dir /opt/bismarck-toolchain
```

### الطريقة 3: مترجم موجود مسبقاً

يكفي ضبط بادئة المترجم:

```bash
export CROSS_COMPILE=/opt/toolchain/bin/mips-openwrt-linux-gnu-
```

وتأكد من:

```bash
${CROSS_COMPILE}gcc --version
```

### إنشاء أرشيف المترجم من سيرفر آخر

إذا كان لديك Toolchain مبني من OpenWrt (GCC 11.2.0) وتريد حزمه:

```bash
./scripts/package-toolchain.sh /path/to/toolchain
```

السكربت يستبعد مجلد `initial` (نسخة GCC الأولية) لتقليل الحجم من ~1.5GB إلى
~880MB غير مضغوط (~250MB مضغوط). بعدها ارفع الملف كـ Release Asset باسم:

```text
toolchain-mips_mips32-nomips16-glibc-gcc11.2.0.tar.xz
```

> ملاحظة: تحذير `environment variable 'STAGING_DIR' not defined` من GCC غير ضار
> ولا يوقف البناء.

## 4. البناء

### الطريقة السريعة

```bash
./scripts/build.sh
```

السكربت ينفّذ الخطوات التالية بالترتيب:

1. `make preconfig_Phoebus_spi_nand_demo` — يهيّئ المشروع (ينفّذ `distclean`
   وينشئ `release/`).
2. `make -C uboot_v2020.01 olddefconfig` — يتحقق من `.config`.
3. `make -C uboot_v2020.01 -j$(nproc)` — يبني U-Boot.
4. `make -C uboot_v2020.01 u-boot.pimg` — ينشئ صورة U-Boot المضغوطة.
5. `make all` — يبني الـ Preloader ويولّد `release/encode_uboot.img`.

### الطريقة اليدوية

```bash
# من جذر المشروع
make preconfig_Phoebus_spi_nand_demo

make -C uboot_v2020.01 olddefconfig
make -C uboot_v2020.01 -j"$(nproc)"
make -C uboot_v2020.01 u-boot.pimg

make all
```

### المخرجات المتوقعة

| الملف | الحجم التقريبي |
|---|---|
| `release/plr.img` | 99,332 بايت (24 صفحة) |
| `uboot_v2020.01/u-boot.bin` | 487,264 بايت |
| `uboot_v2020.01/u-boot.pimg` | 174,128 بايت (تقريبي) |
| `release/encode_uboot.img` | **811,008 بايت** (384 صفحة) |

اختلاف بسيط في حجم `u-boot.pimg` طبيعي لأنه يعتمد على تاريخ/إصدار البناء، لكن
`encode_uboot.img` يجب أن يبقى **811,008 بايت** لأنه 384 صفحة × 2112 بايت.

للتحقق من الصورة الجاهزة:

```bash
cd images
sha256sum -c SHA256SUMS
```

## 5. بنية الصورة

```text
raw page 0   .. 23    : Preloader (24 صفحة)
raw page 24  .. 127   : محجوز/غير مستخدم
raw page 128 .. 255   : نسخة U-Boot رقم 1
raw page 256 .. 383   : نسخة U-Boot رقم 2
```

- كل صفحة 2112 بايت = 2048 بيانات + 64 OOB/ECC.
- إجمالي 384 صفحة = 768K بيانات = منطقة `boot` بالكامل.
- الصورة الناتجة تحتوي OOB جاهزاً، لذلك تُكتب بـ `nand write.raw` أو بمبرمج
  خارجي كما هي، دون أي تحويل إضافي.

## 6. إعداد TFTP والسيريال

### السيريال

- 115200 baud، 8N1، بدون Flow Control.
- استخدم USB-TTL 3.3V، ووصّل **TX/RX/GND فقط** (لا توصّل VCC).
- أوقف الإقلاع بالضغط على مفتاح أثناء ظهور `Hit any key to stop autoboot`.

### سيرفر TFTP

```bash
sudo mkdir -p /srv/tftp
sudo cp images/encode_uboot.img /srv/tftp/
sudo chmod 644 /srv/tftp/encode_uboot.img

sudo tee /etc/default/tftpd-hpa >/dev/null <<'EOF'
TFTP_USERNAME="tftp"
TFTP_DIRECTORY="/srv/tftp"
TFTP_ADDRESS="0.0.0.0:69"
TFTP_OPTIONS="--secure"
EOF
sudo systemctl restart tftpd-hpa
```

إعداد شبكة الحاسوب:

```bash
# مثال: كرت Ethernet متصل بمنفذ LAN في الراوتر
sudo ip addr add 192.168.123.40/24 dev eth0
sudo ip link set eth0 up
ping -c 3 192.168.123.254
```

## 7. التفليش

> ⚠️ **قبل البدء**
> - خذ نسخة كاملة من الفلاش (Full dump) إن أمكن.
> - استخدم مصدر طاقة ثابتاً؛ انقطاع الكهرباء أثناء الكتابة قد يجعل الجهاز غير قابل
>   للإقلاع.
> - لا تلمس مناطق `env` أو `ubidev_*`؛ العملية تكتب منطقة `boot` فقط.

### الطريقة A: أمر `upb` الجاهز

من موجه U-Boot الأصلي (`Phoebus# `):

```text
setenv ipaddr 192.168.123.254
setenv serverip 192.168.123.40
run upb
reset
```

`upb` ينفّذ: تنزيل `encode_uboot.img` إلى `${tftp_base}`، ثم `crc32`، ثم
`nand erase 0x0 ${fl_boot_sz}`، ثم `nand write.raw` بعدد الصفحات.

### الطريقة B: يدوياً (أوضح وأكثر أماناً)

```text
setenv ipaddr 192.168.123.254
setenv serverip 192.168.123.40
tftp 0x81c80000 encode_uboot.img
crc32 0x81c80000 ${filesize}
nand erase 0x0 0xc0000
nand write.raw 0x81c80000 0x0 0x180
reset
```

- `0x180` = 384 صفحة (811008 / 2112 = 384).
- إذا ظهر أن `filesize` مختلف عن 811008، **توقف** ولا تكتب.

### الطريقة C: مبرمج خارجي (CH341A / TL866)

1. افصل الكهرباء عن الراوتر، واقرأ الفلاش كاملاً واحفظ نسخة احتياطية.
2. اكتب `images/encode_uboot.img` عند الإزاحة `0x0` فقط (طول 811,008 بايت).
3. لا تكتب أي بيانات بعد `0xC1800`؛ فهي بداية OOB للصفحة 384 ومنطقة `env`.
4. أعد تركيب الفلاش وأقلع الجهاز.

> لا تستخدم `nand write` العادي (2048 بايت/صفحة) مع هذه الصورة؛ استخدم
> `nand write.raw` أو المبرمج الخارجي.

## 8. التحقق بعد التفليش

من موجه U-Boot الجديد:

```text
version
printenv bootcmd
krvalid
printenv sw_commit
reset
```

المتوقع:

- `bootcmd=if krvalid; then run bootcmd2;else echo Boot aborted.;fi`
- نجاح `krvalid` ثم إقلاع النواة من `ubidev_fw0` أو `ubidev_fw1` حسب `sw_commit`.
- بقاء متغيرات البيئة الأصلية (`sw_commit`, `sw_tryactive`, `fl_*`, `mtdparts`).

### اختبار `tftpput`

بعد ضبط الشبكة:

```text
setenv ipaddr 192.168.123.254
setenv serverip 192.168.123.40
tftpput 0x81c80000 0x1000 test.bin
```

سيُنشأ `test.bin` في مجلد TFTP على السيرفر. الأمر متاح في هذا البوت فقط وليس في
بوت LG الأصلي.

## 9. الاستعادة عند فشل الإقلاع

1. إن كان الـ Preloader سليماً لكن U-Boot تالف: أعد التفليش من Preloader CLI أو
   من U-Boot الموجود في النسخة الثانية/الخارجي.
2. إن كان الجهاز لا يستجيب إطلاقاً: استخدم المبرمج الخارجي لكتابة نسخة الفلاش
   الكاملة الاحتياطية، ثم أعد كتابة `images/encode_uboot.img` عند `0x0`.
3. لا تمسح `ubidev_fw0/1` أو `ubidev_app`؛ فهي تحتوي النظام.

## 10. استكشاف الأخطاء

| المشكلة | الحل |
|---|---|
| `ERROR: cross toolchain not found` | شغّل `./scripts/setup-toolchain.sh` أو اضبط `CROSS_COMPILE`. |
| فشل تنزيل المترجم | نزّل الـ Release Asset يدوياً واستخدم `--file`. |
| `-m32` أو خطأ في `util/lzma` | المشروع يعطّل `-m32` ليعمل على سيرفرات 64-bit حديثة. |
| تحذير `STAGING_DIR` | غير ضار، تجاهله. |
| `tftp` يفشل | تحقق من `serverip`, `ipaddr`, كابل LAN، وجدار الحماية. |
| `nand write.raw` يرفض الحجم | تأكد أن `filesize` = 811008 وأنك تستخدم `write.raw`. |
| الجهاز لا يقلع بعد التفليش | أعد كتابة النسخة الاحتياطية، وتأكد من كتابة 384 صفحة كاملة. |
| تغيّر `sw_commit` | طبيعي؛ `krvalid` يضبطه حسب نجاح فحص CRC للصورتين. |

## 11. ملاحظات تقنية

- البيئة الافتراضية مبنية من بيئة LG الأصلية، وتتضمن `bootcmd` الذي يستدعي
  `krvalid`؛ لذلك لا تستبدلها ببيئة Realtek الافتراضية.
- `CONFIG_ENV_OFFSET=0xC0000` و`CONFIG_ENV_OFFSET_REDUND=0x140000`، والحجم
  `0x20000`؛ هذا يطابق أعلام/CRC البيئة الأصلية.
- عند أول `saveenv` سيعيد U-Boot كتابة الأعلام بصيغته القياسية، وهذا متوافق مع
  البوت الأصلي أيضاً.
- `krvalid` يقرأ `kr_kcrc%d`/`kr_rcrc%d` من البيئة؛ على أجهزة LG التي لا تحتوي
  هذه المتغيرات يطبع `assume fw crc ok` ويعتبر الفحص ناجحاً، كما في البوت الأصلي.
- المصدر الأساسي للـ OEM هو حزمة Realtek Otto/MSDK، وتمت مواءمته مع U-Boot
  2020.01 وبيئة LG.

## 12. تواقيع الصور المرفقة

```text
eff027f17dc1100ba7ad18e310ab995498586b144e28104c0a60a1d33c86f56c  images/encode_uboot.img
6e63875f7117355275b49bf983dee95af91169c5aa28a8f8e7de5908f6aa7a89  images/plr.img
f22f5749894d6524a453606484067c80d88f6f3990372b73c0cf72d133225a6a  images/u-boot.pimg
338540ae2b2592a75b6a8019dd398c1f331bee5f255948e3cccfd75dda1a2e8e  images/u-boot.bin
```

> الصور المرفقة بُنيت من هذا الكود. عند إعادة البناء قد تتغير تواقيع
> `u-boot.bin`/`u-boot.pimg` بسبب تاريخ البناء، لكن يجب أن يبقى حجم
> `encode_uboot.img` = 811,008 بايت.

## 13. أمر `gpio` لاختبار المنافذ

تمت إضافة أمر `gpio` إلى U-Boot لاختبار منافذ RTL8198D الـ96. الأمر مبني داخل
اللوحة (`cmd_gpio_rtk.c`) ولا يحتاج أي تغيير في `.config`، والصورة الجاهزة في
`images/encode_uboot.img` مبنية بعد إضافته.

المنافذ مرقمة من 0 إلى 95 وتُقسم إلى ثلاث مجموعات:

```text
0  .. 31  : PABCD
32 .. 63  : PEFGH
64 .. 95  : PJKMN
```

أمثلة الاستخدام من موجه U-Boot:

```text
gpio status              # عرض سجلات التفعيل والاتجاه والبيانات للمجموعات الثلاث
gpio status -a           # عرض كل المنافذ الـ96 مع تسميات اللوحة المعروفة
gpio status all          # مرادف لـ -a
gpio status 34           # عرض حالة منفذ واحد
gpio dump                # طباعة حالة كل المنافذ الـ96
gpio input 34            # ضبط المنفذ كدخل وقراءة قيمته
gpio set <pin>           # ضبط المنفذ كخرج عالي
gpio set <pin> 0         # ضبط المنفذ كخرج منخفض
gpio clear <pin>         # ضبط المنفذ كخرج منخفض
gpio toggle <pin>        # عكس قيمة الخرج
gpio dir <pin> out       # تغيير الاتجاه فقط (out أو in)
gpio get <pin>           # قراءة الاتجاه والقيمة
gpio en <pin> 1          # ضبط بت تفعيل GPIO في نواة السويتش يدوياً
```

استبدل `<pin>` برقم المنفذ المطلوب (0–95).

ملاحظات:

- `en=1` يعني أن المنفذ مُفعّل كـ GPIO؛ الأمر يفعّل البت تلقائياً عند
  `input`/`set`/`clear`/`toggle`/`dir`.
- `gpio dump` يطبع `I` للدخل و`O` للخرج مع القيمة (`0`/`1`).
- `gpio status -a` يطبع كل منفذ مع تسميته إن كانت معروفة من DTB الأصلي:
  `i2c-scl`، `i2c-sda`، `eth-led`، `wps-button`، `reset-button`،
  `pcie0-reset`، `pcie1-reset`، `wps-led`، و`stock-init`. المنافذ غير المعروفة
  تُطبع بدون تسمية، و`en=1` وحده لا يعني أن اللوحة تستخدم المنفذ.
- GPIO34 هو زر WPS في كود اللوحة (`get_wps_button`)، لذا استخدم معه `input`
  للقراءة فقط ولا تجعله خرجاً إلا إذا كنت تعرف الدائرة.
- تجنب تغيير المنافذ المستخدمة بواسطة NAND أو UART أو Ethernet أثناء الاختبار؛
  ابدأ بمنافذ LED أو الزر إن أمكن.
- سجلات الاتجاه/البيانات موجودة عند `0xB8003300` (إزاحات `0x08/0x0C`،
  `0x24/0x28`، `0x48/0x4C`)، وبت التفعيل عند `0xBB000038` لـ APRO أو
  `0xBB00003C` لـ 9603CVD.
