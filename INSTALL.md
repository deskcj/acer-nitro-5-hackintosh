# Installation guide — Acer Nitro 5 / macOS Sequoia / NitroAurora v4

[Русская пошаговая инструкция](docs/INSTALL-RU.md) · [Project README](README.md)

> This is a documented, tested **model-specific dual-boot** workflow, not a universal installer. Apple's [software licence](https://www.apple.com/legal/sla/) restricts macOS installation to Apple-branded hardware. This project is independent and does not distribute macOS images, a complete EFI, proprietary drivers, Windows boot files, or personal SMBIOS data. Proceed only after making a backup and checking the relevant licences.

## Prerequisites

- Acer Nitro 5 AN515-55 (tested Intel Core i5-10300H/Intel UHD), UEFI, GPT internal disk, and an existing working Windows installation.
- Empty 64 GB USB drive. Preparing the USB erases its current contents. A separate Windows recovery medium is strongly recommended.
- Full backup of Windows data, EFI and a BitLocker recovery key if encryption is enabled.
- Free space for a separate macOS partition. Our installation reserved approximately 250 GB to leave room for development tools and simulators.
- Python 3, [ProperTree](https://github.com/corpnewt/ProperTree), [GenSMBIOS](https://github.com/corpnewt/GenSMBIOS).

## 1. Reserve space for macOS

1. On Windows, open Disk Management (Win+R → `diskmgmt.msc`). Identify the physical disk by model and capacity; record the partition layout.
2. Shrink the Windows partition only if Windows confirms enough space is available. Our second data drive was left untouched. If Windows refuses to shrink to the required size, investigate before proceeding; don't force the operation.
3. Reserve a separate macOS target partition/space. Preserve the Windows, EFI, MSR, recovery and data partitions. **Never erase an entire shared internal disk.**

## 2. Assemble a baseline OpenCore EFI

| Item | Download/source |
|---|---|
| OpenCore 1.0.8 RELEASE X64 | [Acidanthera](https://github.com/acidanthera/OpenCorePkg/releases/tag/1.0.8) |
| Model-specific ACPI and USB map | [Original Acer project by Wissem Ben](https://github.com/iwissemben/Hackintosh-Opencore-Acer-Nitro-5-AN515-55-51QY) |
| Drivers, kexts and exact versions | [Component inventory](docs/COMPONENTS.md) |
| Our recorded installer configuration | [installer.plist](configs/installer.plist) (sanitized template) |
| Detailed configuration reference | [Dortania OpenCore guide](https://dortania.github.io/OpenCore-Install-Guide/) |

1. Extract OpenCore's X64 EFI directory with BOOTx64.efi and OpenCore.efi. Obtain ACPI, drivers and kexts appropriate to the hardware and macOS version from the original projects. Include the dependencies of any selected kext.
2. Copy the applicable repository configuration as `EFI/OC/config.plist`. Compare the hardware settings against your own model. Use ProperTree to reconcile added ACPI tables, kexts and UEFI drivers with the corresponding files on disk. Do not mix releases or copy an unverified configuration blindly.
3. Fill in your own unique PlatformInfo identifiers for the appropriate SMBIOS model (MacBookPro16,1 was used in our installer template). Keep serial, MLB, SystemUUID and ROM private. Never reuse another person's identifiers.
4. Use the exact matching `ocvalidate.exe` against the configuration, and resolve all validation errors. Start on the baseline Intel graphics configuration; the experimental NVIDIA kit is **not** required for installation.

## 3. Prepare an installation USB

In Windows Disk Management or a suitable removable-disk partitioning utility, identify the empty USB drive by size/model and create the following GPT layout. Be absolutely certain you are not repartitioning an internal SSD.

| USB volume | Format | Size |
|---|---|---|
| OPENCORE | FAT32 | 2 GiB |
| UNPLUGGED | exFAT | Remainder |

### Option A: online installation

Use the original [macrecovery utility](https://github.com/acidanthera/OpenCorePkg/tree/1.0.8/Utilities/macrecovery) and select Sequoia in the [version command list](https://github.com/acidanthera/OpenCorePkg/blob/1.0.8/Utilities/macrecovery/recovery_urls.txt). Open Command Prompt in the extracted macrecovery folder and run the following Sequoia command from the linked upstream list:

```bat
py macrecovery.py -b Mac-7BA5B2D9E42DDD94 -m 00000000000000000 download
```

Place the resulting recovery directory and your prepared EFI on OPENCORE. This requires reliable Internet access during setup.

Our previous online attempt failed with PKDownloadError 14; the offline route below succeeded.

### Option B: offline installation (our tested approach)

1. Extract [gibMacOS](https://github.com/corpnewt/gibMacOS), run `gibMacOS.bat` in Windows and select the number corresponding to the Sequoia 15.x release. Open its downloaded release directory to obtain the Intel-compatible Sequoia 15.x full InstallAssistant.pkg from Apple's servers (avoid Apple Silicon-only or beta builds). The original recorded package was approximately 15.65 GB; [historical size and SHA-256](docs/InstallAssistant.manifest.json) apply only to that exact package.
2. Download [UnPlugged](https://github.com/corpnewt/UnPlugged) from its author. Sequoia Recovery may not mount exFAT automatically. The author's [Sonoma-and-later guidance](https://github.com/corpnewt/UnPlugged#notes-for-sonoma-and-later) explains using an earlier recovery such as Monterey while placing the newer installer on exFAT. For a separate Monterey recovery download, run the command below in a different extracted working folder so it does not overwrite the Sequoia download. Format exFAT with an allocation unit no larger than 1 MiB.

```bat
py macrecovery.py -b Mac-E43C1C25D4880AD6 -m 00000000000000000 download
```
3. Copy your EFI and recovery directory to OPENCORE; copy the full, unbroken InstallAssistant.pkg and UnPlugged.command to UNPLUGGED. If following the author's image-extraction method rather than package expansion, also place the Sequoia recovery image alongside the package.
4. Check the resulting structure (Sequoia package in the exFAT volume):

    OPENCORE (FAT32)
      EFI/
        BOOT/BOOTx64.efi
        OC/OpenCore.efi
        OC/config.plist
        OC/ACPI/
        OC/Drivers/
        OC/Kexts/
      com.apple.recovery.boot/
        BaseSystem.dmg
        BaseSystem.chunklist

    UNPLUGGED (exFAT)
      InstallAssistant.pkg
      UnPlugged.command
      BaseSystem.dmg (only if needed for image extraction)

Safely eject the USB and confirm both volumes and the copied files are readable.

## 4. Boot from the USB

1. Shut down, power on, press F2 if you need to inspect firmware. The tested configuration used UEFI mode with firmware Secure Boot disabled. Understand security implications and preserve any BitLocker recovery key before changing settings. Do not blindly change storage controller mode, TPM, or other settings.
2. Exit without unrelated firmware changes. Press F12 to open Acer's temporary boot menu. If disabled, use the corresponding F12 Boot Menu setting on supported Acer models.
3. Choose the **UEFI USB**, not Windows Boot Manager. In OpenCore choose the external recovery/Base System item. If this fails, correct the USB EFI before touching the internal disk.

## 5. Install macOS

1. In Recovery, open Disk Utility, View → Show All Devices. Identify only the preallocated macOS target by its recorded size/location. Prepare that target as APFS, e.g. named macOS. Do **not** erase the whole disk or any Windows volume.
2. For online installation, open Install macOS and point it to the new APFS volume.
3. For offline installation, open Recovery's Terminal and locate the exFAT USB:

    ls /Volumes
    cd /Volumes/UNPLUGGED
    ls
    bash UnPlugged.command

   If not present, follow the author's appropriate recovery/mounting instructions. Never guess disk identifiers.
4. Select the matching installer source (package expansion when available), carefully select your new APFS target, review the proposed operations and proceed. Keep the Terminal open while UnPlugged launches the installer.
5. The computer may restart several times. Use F12 to select the same USB EFI, then select the newly created **internal macOS Installer** in OpenCore until installation is complete. Do not restart the recovery installation from scratch each time.
6. Select the installed macOS volume and complete setup. Verify the desktop, Wi-Fi, speakers, input devices, displays and Windows fallback before attempting internal EFI changes.

## 6. Boot without USB

Preserve both systems. Create a full private backup of the internal EFI first. Identify the correct internal EFI partition, then copy only the required OC directory and separately registered launcher path; do not overwrite Microsoft, the existing BOOTx64.efi, other OS directories, or the partition itself.

On this Acer, the original automatically created OpenCore firmware entry caused an F2 setup issue. The [tested separate OpenCore Launcher workaround](docs/BOOT-PICKER.md#alternative-launch-path) preserves the original Microsoft loader and uses an independent path pointing to an official OpenCore bootstrap. This advanced step requires verifying the actual firmware entry/device path on your own machine, not copying another computer's identifiers.

Initially keep Windows Boot Manager first and verify the launcher with F12. Confirm both operating systems load, then optionally prioritize the separate OpenCore Launcher. Maintain working Windows and recovery USB entries as fallback.

## 7. Install our NitroAurora v4 picker

**Latest version:** [NitroAurora v4 Sapphire Bloom](docs/NITROAURORA-V4.md) and [eight-file ZIP](nitroaurora/v4/NitroAurora-v4-SapphireBloom.zip). Follow the new v4 instructions with a backup and separate test USB. The historical v3 procedure is retained below.

Only after a baseline working OpenCore 1.0.8 setup exists:

1. Back up the active EFI including the original OpenCanopy.efi and Resources. Test on an independent USB EFI first.
2. Download the [source patch](nitroaurora/v3/NitroAurora-v3-minimal.patch); follow the [matching OpenCanopy build instructions](nitroaurora/v3/README.md). The compiled EFI driver is not distributed here; build it from the pinned open-source upstream.
3. Make a copy of a complete working OpenCanopy resource set (including all required fonts and icons) at `EFI/OC/Resources/Image/DeskCJ/NitroAurora`.
4. Apply the [original Dark v2 icon overlay](themes/NitroAurora-Dark-v2/) and then the [v3 artwork](themes/NitroAurora-v3/) (Background.icns, Restart.icns, ShutDown.icns), retaining other resources. The README and artwork generator are not boot resources. Replace **only the test EFI's** OpenCanopy.efi with your matching build.
5. In the existing configuration use:

| Misc → Boot | Value |
|---|---|
| PickerMode | External |
| PickerVariant | DeskCJ\NitroAurora |
| ShowPicker | true |
| Timeout | 15 |
| PickerAttributes | 144 on our tested setup; review for your configuration |
| LauncherOption | Disabled for the separately registered launcher workaround |

6. Validate config.plist and boot the USB. The countdown should appear; arrow navigation should cancel it. Select Windows/macOS by icon/keyboard then Enter. The last eligible OS **selected for launch** should be highlighted on the next picker startup, and the timeout should boot it. Test both OS entries and the power controls.
7. After successful testing, install only the four modified overlay files (OpenCanopy.efi and the three v3 graphics) on a backed-up working EFI with the v2/base theme already in place. Keep Windows Boot Manager available. See [hardware results and rollback](docs/NITROAURORA-V3.md).

## 8. Known limitations and recovery

- Brief duplicated Apple logos can occur during boot; the desktop renders normally afterwards on the recorded laptop.
- Internal 1920×1080 display at 144 Hz once became blank with HDMI attached. Switching the internal screen to 60 Hz restored it. Treat higher refresh modes as experimental.
- RTX 3050 acceleration is a separate experimental driver path. Do not add it to a baseline installer until the normal setup passes.
- Windows and macOS may use different assumptions about the RTC. Our five-hour discrepancy was addressed with Windows' RealTimeIsUniversal setting and Microsoft time synchronization; preserve the correct timezone.
- If the picker fails, use F12/Windows Boot Manager or your known-good recovery USB and restore the original EFI overlay. Do not repartition or reset firmware to fix cosmetic issues.

More references: [Driver sources](docs/COMPONENTS.md) · [Recovery](docs/RECOVERY.md) · [NitroAurora v3](docs/NITROAURORA-V3.md) · [Upstream OpenCore installation guide](https://dortania.github.io/OpenCore-Install-Guide/)

This is not a guarantee of stability on other hardware. All upstream components remain subject to their own licensing terms.
