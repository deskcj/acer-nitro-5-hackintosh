<div align="center">

# Acer Nitro 5 Hackintosh

### AN515-55 | macOS Sequoia | OpenCore 1.0.8

![OpenCore](https://img.shields.io/badge/OpenCore-1.0.8-8b5cf6?style=flat-square) ![Platform](https://img.shields.io/badge/Acer_Nitro_5-AN515--55-0b7bc0?style=flat-square) ![macOS](https://img.shields.io/badge/macOS-Sequoia-555555?style=flat-square) ![License](https://img.shields.io/badge/Configurations-BSD--3--Clause-green?style=flat-square)

**Configuration snapshots, hardware notes and reproducible recovery references.**

[Hardware](#hardware) | [Configuration files](#configuration-files) | [Downloads](#original-downloads) | [Recovery notes](docs/RECOVERY.md) | [Credits](#credits--licensing)

</div>

> **Important:** This independent community reference is not an Apple-supported installation. Apple's macOS licence restricts installation and use to Apple-branded computers. Read the applicable licence before using any software. This project does not distribute macOS, Apple recovery images, Windows boot files, proprietary firmware, third-party executables or personal machine identifiers. It does not provide any warranty or promise of compatibility.

## Hardware

| Component | Configuration / status |
|---|---|
| Laptop | Acer Nitro 5 AN515-55 (verified in Windows); base EFI targets AN515-55-51QY |
| Bootloader | OpenCore 1.0.8 |
| CPU / iGPU | Intel Core i5-10300H @ 2.50 GHz / Intel UHD Graphics |
| OS | macOS Sequoia configuration; desktop and Android development tooling previously launched |
| Dual boot | Windows 11 Pro + macOS; preserve Windows EFI independently |
| Audio | AppleALC configuration; retest speakers and microphone |
| Network | RealtekRTL8111 / ForbiddenItlwm; optional itlwm + HeliPort |
| NVIDIA GeForce RTX 3050 Laptop GPU | Experimental NullMoth v3.4.1; acceleration and external HDMI are NOT confirmed |
| Sleep, camera, ports | Hardware-specific; not all features verified |
| NitroAurora boot picker theme | Configured locally; visual boot verification pending, not included in this public snapshot |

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
