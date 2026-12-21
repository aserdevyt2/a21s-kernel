# A21s Kernel

A custom [Linux](https://en.wikipedia.org/wiki/Linux) / Android kernel built for the [Samsung Galaxy A21s](https://m.gsmarena.com/samsung_galaxy_a21s-10239.php) (Exynos 850).

## Features

- [KernelSU-Next](https://github.com/KernelSU-Next/KernelSU-Next) support
- [SuSFS](https://github.com/sidex15/susfs4ksu-module) support
- CPU [overclock](https://en.wikipedia.org/wiki/Overclocking) up to **2210 MHz** (2.21 GHz)

## Compatibility

- **Tested on:** Samsung Galaxy A21s (`SM-A217F`) running **LineageOS 24.0**
- Other A21s variants/ROMs may work, but always back up first and proceed at your own risk.

## Prerequisites

- An unlocked bootloader on your Galaxy A21s
- A custom recovery installed (**TWRP** or **LineageOS Recovery**)
- A PC with **ADB** installed (only needed if using LineageOS Recovery sideloading)

## Installation

> ⚠️ **Warning:** Flashing a custom kernel carries a risk of bootloops or soft-bricking. You **must** take a full backup of at least your `boot.img` (or your entire device) before proceeding. Unlocking your bootloader and flashing custom kernels will also trip Knox.

### 0. Uninstall Magisk (If Installed)

Because this kernel comes with **KernelSU-Next** built in, you should uninstall **Magisk** first to avoid root conflicts or bootloops.

- **From inside Android (Recommended):**
  1. Open the **Magisk** app.
  2. Tap **Uninstall Magisk** → **Complete Uninstall**.
  3. Let it restore the stock `boot.img` and reboot (or flash your ROM's stock `boot.img` right after if you want to be extra clean).
- **From Custom Recovery (Alternative):**
  1. Rename your `Magisk-vXX.X.apk` file to `uninstall.zip`.
  2. Flash `uninstall.zip` in TWRP or sideload it via LineageOS Recovery.

### 1. Download the Files

Download both of the following from the [Releases](https://github.com/aserdevyt2/a21s-kernel/releases/) page:
- The **kernel `.zip`** file
- The **KernelSU-Next manager `.apk`**

---

### Option A: Flashing with TWRP

#### Back Up Your Current Boot Image
1. Power off your phone completely.
2. Boot into **TWRP** recovery (hold **Volume Up + Power** while connected to a PC/USB cable).
3. Tap **Backup** on the TWRP main menu.
4. Check **Boot** (you can also check **Data** and **Super** if you want a full device backup).
5. *(Optional)* Tap **Select Storage** if you want to save the backup to an SD card or USB OTG drive.
6. **Swipe to Backup** and wait until it completes.
   - *Verify:* You should see "Backup Complete" and the new folder saved inside `TWRP/BACKUPS/`.

#### Flash the Kernel Zip
1. Go back to the TWRP main menu and tap **Install**.
2. Browse to and select the downloaded **A21s kernel `.zip`** file.
3. **Swipe to confirm Flash** and wait for the installer to finish.
   - *Verify:* Confirm there are no red error lines in the output log.
4. Tap **Reboot System**.
   - *Bootloop Recovery:* If your device gets stuck in a bootloop, boot back into TWRP, tap **Restore**, select your saved **Boot** backup, and swipe to restore.

---

### Option B: Flashing with LineageOS Recovery

> 💡 **Note:** LineageOS Recovery doesn't have a built-in partition backup menu like TWRP. Before flashing, make sure you have a copy of your ROM's stock `boot.img` (extracted from the LineageOS zip or dumped via root/adb if you already have root).

#### Flash the Kernel Zip (via ADB Sideload)
1. Power off your phone completely and boot into **LineageOS Recovery** (hold **Volume Up + Power** while connected to a PC/USB cable).
2. Tap **Apply update** → **Apply from ADB**.
3. On your PC, open a terminal/command prompt in the folder where you saved the kernel zip and run:
   ```bash
   adb sideload <kernel-filename>.zip
   ```
4. If recovery prompts about signature verification, tap **Yes** to continue installing.
   - *Verify:* Wait until the terminal shows `Total xfer: 1.00x` or `~47%` and recovery reports the install is complete with no errors.
5. Tap the back arrow and select **Reboot system now**.
   - *Bootloop Recovery:* Boot into Download Mode and flash your backed-up `boot.img` back, or sideload your full LineageOS ROM zip again in LineageOS Recovery to restore the stock kernel.

---

### 2. Install the Manager App

1. Once Android boots up, open your file manager and locate the **KernelSU-Next `.apk`** you downloaded.
2. Tap it to install (allow "Install from unknown sources" if prompted).
3. Open **KernelSU-Next** to confirm the kernel is active and working.

## Building from Source

You can compile this kernel yourself on an **x86_64 Arch Linux** host, on **Debian/Ubuntu**, or inside a Linux chroot/container (`proot-distro` on Termux).

### 1. Install Build Dependencies

- **On x86_64 Arch Linux (Cross-compiling for `arm64`):**
  ```bash
  sudo pacman -Syu --needed \
    base-devel clang lld llvm aarch64-linux-gnu-gcc \
    aarch64-linux-gnu-binutils arm-none-eabi-gcc bc flex bison \
    openssl pahole libelf cpio unzip zip python3 git
  ```
- **On Debian / Ubuntu (or `proot-distro`):**
  ```bash
  sudo apt update && sudo apt install -y \
    git build-essential bc bison flex libssl-dev libelf-dev \
    clang lld llvm llvm-dev cpio unzip zip python3
  ```

### 2. Clone the Repository

```bash
git clone --depth=1 https://github.com/aserdevyt2/a21s-kernel.git
cd a21s-kernel
```

### 3. Configure KernelSU, Manual Hooks, SuSFS & Disable LLVM LTO

Generate the base config for the Galaxy A21s, then enable **KernelSU**, **manual hooks**, and **SuSFS**, while disabling **LLVM LTO** (`CONFIG_LTO_NONE=y`) so linking doesn't stall or run out of memory on lower-resource machines:

```bash
export ARCH=arm64
export SUBARCH=arm64

# Generate base defconfig
make O=out ARCH=arm64 exynos850-a21snsxx_defconfig

# Enable KernelSU, manual hooks, and SuSFS; disable LLVM LTO
scripts/config --file out/.config \
  -e CONFIG_KSU \
  -e CONFIG_KSU_MANUAL_HOOK \
  -e CONFIG_KSU_SUSFS \
  --set-val CONFIG_LTO_NONE y \
  -d CONFIG_LTO_CLANG \
  -d CONFIG_LTO_CLANG_THIN \
  -d CONFIG_LTO_CLANG_FULL

# Sync config options cleanly
make O=out ARCH=arm64 olddefconfig
```

> 💡 **Tip:** If your kernel source uses different Kconfig symbol names (for example `CONFIG_KSU_SUSFS_HAS_MAGIC_MOUNT` or `CONFIG_LTO=n`), inspect `out/.config` or run `make O=out ARCH=arm64 menuconfig` to verify your options before compiling.

### 4. Compile the Kernel

- **On x86_64 Arch Linux (using `aarch64-linux-gnu-` cross-toolchain + LLVM):**
  ```bash
  make -j$(nproc) O=out ARCH=arm64 \
    CC=clang \
    LD=ld.lld \
    AR=llvm-ar \
    NM=llvm-nm \
    OBJCOPY=llvm-objcopy \
    OBJDUMP=llvm-objdump \
    STRIP=llvm-strip \
    CROSS_COMPILE=aarch64-linux-gnu- \
    2>&1 | tee build.log
  ```
- **On Debian / Ubuntu (or Termux/proot — use `-j2` if RAM is tight):**
  ```bash
  make -j$(nproc) O=out ARCH=arm64 \
    CC=clang \
    LLVM=1 \
    LLVM_IAS=1 \
    CROSS_COMPILE=aarch64-linux-gnu- \
    CROSS_COMPILE_ARM32=arm-linux-gnueabi- \
    2>&1 | tee build.log
  ```

### 5. Package with AnyKernel3

Once the build finishes, verify that `out/arch/arm64/boot/Image` (or `Image.gz`) was built cleanly, then clone **AnyKernel3** and create your flashable zip:

```bash
git clone --depth=1 https://github.com/osm0sis/AnyKernel3.git
cp out/arch/arm64/boot/Image AnyKernel3/
cd AnyKernel3
zip -r9 ../A21s-Kernel-AnyKernel3.zip * -x .git README.md
```

Your flashable zip will be ready one folder up as `A21s-Kernel-AnyKernel3.zip`.

## License

This project is licensed under the terms found in the [COPYING](https://github.com/aserdevyt2/a21s-kernel/blob/main/COPYING) file.

## Screenshots

<p align="center">
  <img width="300" alt="KernelSU-Next Screenshot 1" src="https://github.com/user-attachments/assets/2aa16a15-e2b1-48b0-83a3-a1b325188912" />
  <img width="300" alt="KernelSU-Next Screenshot 2" src="https://github.com/user-attachments/assets/70b73f3e-71fd-49d4-97b0-f5a5c5267fac" />
</p>