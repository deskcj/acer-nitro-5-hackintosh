# Recovery checklist

For a new setup, start with the [full installation guide](../INSTALL.md) or [Russian instructions](INSTALL-RU.md). This page is the shorter recovery reference.

This documents the original drive layout and configuration backups. Review the applicable licensing and each upstream project's instructions. Apple restricts macOS use to Apple-branded hardware. No Apple software is included or mirrored here.

## 1. Inventory, backup, validate

- Record the actual laptop model and installed hardware; back up all important files and the existing EFI partition.
- Keep the original machine-specific serial, MLB, UUID and ROM values private. All copies in this repository have placeholders.
- Review your UEFI firmware settings and storage configuration. Never change disk controller mode on an existing system without a recovery plan.
- Download [OpenCore 1.0.8](https://github.com/acidanthera/OpenCorePkg/releases/tag/1.0.8) and the [original model-specific EFI](https://github.com/iwissemben/Hackintosh-Opencore-Acer-Nitro-5-AN515-55-51QY).
- Compare the original hardware-specific ACPI and USB map; use the upstream versions applicable to your hardware. See [COMPONENTS.md](COMPONENTS.md).
- Select the desired configuration snapshot, review its settings alongside the upstream OpenCore documentation, restore valid identity values privately, and use the matching ocvalidate version. A syntactically valid plist alone does not guarantee bootability.

## 2. Original USB layout

The original 64 GB removable drive contained two GPT partitions:

| Name | Format | Size | Historical contents |
|---|---|---:|---|
| OPENCORE | FAT32 | 2 GiB | OpenCore EFI and Apple recovery image |
| UNPLUGGED | exFAT | Remaining space | Full InstallAssistant.pkg, UnPlugged utility and optional Wi-Fi/GPU downloads |

If recreating a removable backup, use an empty USB and verify the target disk carefully before formatting. Never format internal disks or Windows partitions by mistake. Keep the existing working USB until the replacement has been independently verified.

## 3. Installer source and file verification

Apple's supported download instructions: https://support.apple.com/en-us/102662

The original full locally archived installer was 15,653,327,810 bytes. The separately recorded hash and previous transport split are in [InstallAssistant.manifest.json](InstallAssistant.manifest.json). The original four files were only used for transportation; the exFAT partition stores the single full package. A different Apple release will not match this historical hash.

The upstream projects used for recovery and installer preparation were:
- https://github.com/acidanthera/OpenCorePkg/tree/master/Utilities/macrecovery
- https://github.com/corpnewt/gibMacOS
- https://github.com/corpnewt/UnPlugged

Refer to their own documentation for legal usage, current versions, and installation workflows. Online recovery requires a network connection; a full offline installer avoids a second large download, but its storage and compatibility requirements still apply.

For a historical downloaded package, PowerShell can compare the SHA-256:
    Get-FileHash -LiteralPath '.\InstallAssistant.pkg' -Algorithm SHA256

## 4. Drivers and post-install checks

- Use the exact source for each OpenCore driver and kext in [COMPONENTS.md](COMPONENTS.md). No binary payloads are redistributed here.
- Compare the current system version with the driver's compatibility list. Do not assume the newest version is compatible.
- Verify built-in display, audio output and microphone, Wi-Fi, Bluetooth, Ethernet, USB, keyboard, touchpad, sleep and external displays individually.
- The RTX 3050 driver is experimental, although Metal 3 and the external 1920 × 1080 / 75 Hz HDMI display were demonstrated on this laptop. The original boot configuration has a dGPU-disabled SSDT; treat the RTX kit as a separate experiment, not part of the baseline. Use the original release's instructions and rollback procedure; keep a known-good configuration.
- Do not overwrite the Windows EFI boot directory or remove the Windows boot entry.

## 5. Private recovery backup

Keep your complete original local EFI, personal identity settings and separately obtained installer/media on your own secure storage. Do not upload personal IDs, proprietary binaries or the installer to GitHub. This repository is a reference for reconstructing that private kit, not a byte-for-byte system image.
