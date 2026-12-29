<div align="center">

# Acer Nitro 5 Hackintosh

### AN515-55 | macOS Sequoia | OpenCore 1.0.8

![OpenCore](https://img.shields.io/badge/OpenCore-1.0.8-8b5cf6?style=flat-square) ![Platform](https://img.shields.io/badge/Acer_Nitro_5-AN515--55-0b7bc0?style=flat-square) ![macOS](https://img.shields.io/badge/macOS-Sequoia-555555?style=flat-square) ![License](https://img.shields.io/badge/Configurations-BSD--3--Clause-green?style=flat-square)

**Configuration snapshots, hardware notes and reproducible recovery references.**

<img src="assets/nitroaurora-v4-on-acer-generated.jpg" alt="Generated Acer Nitro 5 illustration showing the NitroAurora v4 Sapphire Bloom boot menu" width="820" />

*AI-generated laptop illustration based on the Acer Nitro 5 and the actual v4 emulator screenshot. Hardware deployment is verified; physical boot retest is pending.*

[Installation guide](INSTALL.md) | [Инструкция на русском](docs/INSTALL-RU.md) | [Compatibility](#hardware-and-compatibility-status) | [Configuration files](#configuration-files) | [Downloads](#original-downloads) | [Recovery notes](docs/RECOVERY.md) | [NitroAurora v4](docs/NITROAURORA-V4.md) | [Download v4](nitroaurora/v4/NitroAurora-v4-SapphireBloom.zip) | [Credits](#credits--licensing)

</div>

> **Important:** This independent community reference is not an Apple-supported installation. Apple's macOS licence restricts installation and use to Apple-branded computers. Read the applicable licence before using any software. This project does not distribute macOS, Apple recovery images, Windows boot files, proprietary firmware, unmodified third-party executables or personal machine identifiers. It does not provide any warranty or promise of compatibility.

## Installation

**Start here:** [Step-by-step installation (English)](INSTALL.md) | [Пошаговая инструкция (русский)](docs/INSTALL-RU.md)

Covers preparing the USB and EFI, safely allocating macOS space beside Windows, online/offline installation, the first boot and installing our NitroAurora v4 picker. Read the backup and hardware-specific warnings before starting.

## Hardware and compatibility status

**Legend:** ✅ confirmed working · ⏳ pending/retest/in progress · ❌ known issue or not implemented

| Component | Status | Notes |
|---|:---:|---|
| Laptop | ✅ | Acer Nitro 5 AN515-55 (verified in Windows); base EFI targets AN515-55-51QY |
| OpenCore 1.0.8 | ✅ | Bootloader and recovery menu previously booted successfully |
| macOS Sequoia | ✅ | Offline installation completed; desktop launched |
| Windows 11 Pro | ✅ | Installed and activated |
| Dual boot | ✅ | Both Windows and macOS boot from NitroAurora. Automatic picker on normal restart confirmed; Windows Boot Manager retained as fallback |
| CPU | ✅ | Intel Core i5-10300H @ 2.50 GHz; macOS booted and development apps ran |
| Intel UHD / internal display | ✅ | 1920 × 1080; 144 Hz intermittently blanked with HDMI, 60 Hz restored the internal screen |
| NVIDIA GeForce RTX 3050 Laptop GPU | ✅ | Metal 3 and external HDMI were demonstrated; NullMoth v3.4.1 kit remains experimental |
| External HDMI display | ✅ | 1920 × 1080 at 75 Hz via RTX 3050 |
| iOS / SwiftUI development | ✅ | SwiftUI app built, installed and launched on the recorded iOS 26.3.1 test target |
| Android / Kotlin development | ✅ | Android 15 and Kotlin app launched |
| Offline installer USB | ✅ | Recovery and full installer checksums verified |
| Online installer | ❌ | Previous attempt failed with PKDownloadError 14; offline method succeeded |
| Interface smoothness / lag | ⏳ | Lag was previously observed; both displays now work at 60 Hz internal / 75 Hz external; long-term performance still under test |
| Intel AX201 Wi-Fi | ⏳ | Driver match confirmed; repeat connectivity, stability and fallback tests |
| Killer E2600 Ethernet | ⏳ | Driver match confirmed; repeat network test |
| Bluetooth | ⏳ | Intel Bluetooth driver present; full test pending |
| Audio / microphone | ⏳ | AppleALC configuration present; repeat audio tests |
| USB / keyboard / touchpad / webcam | ⏳ | Hardware-specific tests pending; not guaranteed |
| Sleep / wake / battery | ⏳ | Retest required |
| NitroAurora v3 boot picker | ✅ | Previous hardware-tested baseline; live 15-second timer and last OS verified |
| NitroAurora v4 Sapphire Bloom | ⏳ | Full X64 RELEASE and VM tests passed; deployed to Acer with verified hashes on 29 December 2026; physical reboot retest pending |
| Acer firmware setup (F2) | ✅ | Opened after removal of problematic auto-created OpenCore entry; also opened with the alternative launcher registered |
| Last OS / automatic selection | ✅ | Observed last macOS and Windows selection, and timeout boot on Acer |
| Menu restart/shutdown controls | ⏳ | Both verified in QEMU/OVMF; physical control regression pending |
| macOS boot animation | ⚠️ | Occasional transient duplicated Apple logo; desktop renders normally |

*Last recorded hardware tests: 26 December 2026. Working means observed on this laptop, not guaranteed compatibility with every hardware revision or later driver build. Retest results will be published here.*

## NitroAurora v4 — Sapphire Bloom

A redesigned OpenCanopy picker for OpenCore 1.0.8 with a sapphire-blue glass theme, single-click boot on normal Windows and macOS entries, a live circular countdown, labeled Restart and Shutdown controls, and remembered last OS.

- **[Download the v4 overlay ZIP](nitroaurora/v4/NitroAurora-v4-SapphireBloom.zip)** — the exact eight verified EFI files from the installed build, plus source, license, SHA-256 checksums and test logs.
- [Installation, validation and rollback](docs/NITROAURORA-V4.md)
- [Source patches, build and tests](nitroaurora/v4/)
- [Previous v3 documentation](docs/NITROAURORA-V3.md) · [Legacy recovery notes](docs/BOOT-PICKER.md)

<img src="assets/nitroaurora-v4-qemu.png" alt="Actual QEMU/OVMF v4 boot picker screenshot at 1920 × 1080" width="820" />

*Actual isolated QEMU/OVMF screenshot, not a photograph of the installed laptop. Test entries launched synthetic UEFI stubs, not real operating systems.*

**Status:** X64 release build and host tests passed; QEMU verified both single-click paths, Enter, last-OS selection, the circular countdown, and power buttons. On 29 December the new eight-file overlay was installed on the Acer. All file hashes, untouched boot configuration, firmware entries and FAT32 checks passed; a physical reboot test of v4 is still pending.

The archive is **not a complete bootable EFI**. It includes our modified BSD-licensed OpenCanopy build only, not third-party hardware drivers, Windows boot files or macOS installers. Preserve the original EFI and a recovery route.

## Configuration files

| File | Purpose |
|---|---|
| [installer.plist](configs/installer.plist) | Snapshot from the original installer USB |
| [installed-backup.plist](configs/installed-backup.plist) | Snapshot from the installed-system backup dated 2026-12-25 |
| [itlwm-fallback.plist](configs/itlwm-fallback.plist) | Alternative Wi-Fi configuration |
| [Components](docs/COMPONENTS.md) | Versions, official developer links and placement |
| [File fingerprints](docs/EFI-SHA256.txt) | SHA-256 reference list for original EFI binaries; files are not included |
| [Recovery notes](docs/RECOVERY.md) | USB layout and restoration checklist |
| [Installer manifest](docs/InstallAssistant.manifest.json) | Historical exact-size and SHA-256 reference for the locally saved installer |
| [Driver fingerprints](docs/driver-sha256.txt) | SHA-256 references for locally archived driver downloads |

**These configuration templates are not a complete bootable EFI.** Obtain dependencies from their respective developers, then review and validate the configuration. Machine identifiers are placeholders. Keep your original private identifiers separately; do not share them. Do not copy the installed backup onto a different machine blindly.

## Original downloads

| Project | Source |
|---|---|
| Acer model-specific base EFI | [Wissem Ben](https://github.com/iwissemben/Hackintosh-Opencore-Acer-Nitro-5-AN515-55-51QY) |
| OpenCore 1.0.8 | [Acidanthera release](https://github.com/acidanthera/OpenCorePkg/releases/tag/1.0.8) |
| Official macOS download information | [Apple Support](https://support.apple.com/en-us/102662) |
| Recovery utility | [OpenCore macrecovery](https://github.com/acidanthera/OpenCorePkg/tree/master/Utilities/macrecovery) |
| Apple software catalog downloader | [corpnewt/gibMacOS](https://github.com/corpnewt/gibMacOS) |
| Offline installer utility | [corpnewt/UnPlugged](https://github.com/corpnewt/UnPlugged) |
| RTX 3050 experimental driver | [NullMoth v3.4.1](https://github.com/nullmoth/nvidia-macos-driver/releases/tag/v3.4.1) |
| Intel Wi-Fi | [ForbiddenItlwm](https://github.com/retropineaple/ForbiddenItlwm/releases) |
| Intel Wi-Fi fallback | [itlwm v2.3.0](https://github.com/OpenIntelWireless/itlwm/releases/tag/v2.3.0) / [HeliPort](https://github.com/OpenIntelWireless/HeliPort/releases) |
| Configuration tools | [ProperTree](https://github.com/corpnewt/ProperTree) / [GenSMBIOS](https://github.com/corpnewt/GenSMBIOS) |

See [COMPONENTS.md](docs/COMPONENTS.md) for all remaining dependencies. Use their version-specific release notes and licence terms. This repository does not mirror installer or driver packages.

## Credits & licensing

Configuration work is based on the Acer Nitro 5 EFI project by **Wissem Ben**, under its BSD 3-Clause licence; the original copyright and terms are preserved in [LICENSE](LICENSE). OpenCore belongs to Acidanthera and its contributors; other components belong to their respective authors. Their respective software licences apply; credit does not imply affiliation or endorsement. See [Apple software licence agreements](https://www.apple.com/legal/sla/).

Independent, non-commercial documentation; not affiliated with Apple, Acer, NVIDIA or NullMoth.


---

## ❤️ Support the project

This is independent work on a real Acer Nitro 5: preparing and documenting OpenCore configurations, testing hardware compatibility, investigating graphics and performance issues, and preserving recovery references for future experiments.

If you find this project useful, you can support the time spent on testing and documentation. Donations are entirely voluntary and do not purchase software, support, or any guaranteed result or delivery date.

[![Support via DonationAlerts](https://img.shields.io/badge/Support-DonationAlerts-orange?style=for-the-badge)](https://www.donationalerts.com/r/deskcj)

You can also help **without donating**: star the repository, share your experience, and report reproducible results with your laptop model, macOS build, OpenCore version, graphics configuration and the feature tested. Please remove serial numbers, UUIDs and other personal data before posting any logs.

## Contact me

[![Telegram](https://img.shields.io/badge/Contact-Telegram-26A5E4?style=for-the-badge&logo=telegram&logoColor=white)](https://t.me/deskcj) [![Send an email](https://img.shields.io/badge/Contact-Email-D14836?style=for-the-badge&logo=gmail&logoColor=white)](mailto:deskcj@gmail.com)

## Disclaimer

This is an independent community project, **not affiliated with or endorsed by Apple, Acer, Intel, NVIDIA, Acidanthera or NullMoth**. Product and company names identify the hardware and technologies discussed; their respective owners retain their rights.

The configurations and notes are provided **as is**, without a warranty or promise of compatibility, stability, performance or support. Experimental boot and graphics configurations can cause boot failures, crashes or data loss. Back up your system and maintain a tested recovery method before making changes.

Apple's macOS licence restricts installation and use to Apple-branded computers. No Apple installer, recovery image, proprietary firmware, or third-party driver binaries are distributed by this repository. External software remains subject to its own licensing and terms; nothing here grants additional rights to use or redistribute it.

<div align="center">

**Thank you for supporting independent research and responsible testing.**

</div>
