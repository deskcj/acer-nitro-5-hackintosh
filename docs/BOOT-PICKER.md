# NitroAurora Dark v2 — custom OpenCanopy theme and Acer UEFI recovery notes

> **Updated:** The final [NitroAurora v3](NITROAURORA-V3.md) is now hardware-tested. This page preserves v2 artwork and the historical Acer recovery procedure.

**Tested on:** Acer Nitro 5 AN515-55, Insyde firmware V2.09, OpenCore 1.0.8, 25 December 2026.

![Illustration of the NitroAurora Dark v2 boot picker](../assets/nitroaurora-dark-v2.png)

*The image is an AI-generated illustration based on the tested laptop and picker layout, not a hardware screenshot.*

## What is custom?

- **NitroAurora Dark v2** is this project's custom OpenCanopy visual overlay: original blue aurora background, Windows and graphite macOS tiles, cyan selection frame, and a hidden arrow button.
- The native OpenCanopy picker and OpenCore bootloader are Acidanthera's software, not a new bootloader developed by DeskCj. Obtain those from the [official OpenCore release](https://github.com/acidanthera/OpenCorePkg/releases/tag/1.0.8).
- The five overlay assets are provided in [themes/NitroAurora-Dark-v2](../themes/NitroAurora-Dark-v2/). They are not a standalone OpenCanopy theme. The necessary remaining base/theme resources must come from your existing working theme or [OcBinaryData](https://github.com/acidanthera/OcBinaryData), under their applicable terms.
- Apple, Windows and Acer branding identify compatibility only. This independent documentation is not endorsed by those companies.

## Visual setup

**Back up your active EFI and retain a verified recovery USB before changing anything.**

1. Use OpenCore 1.0.8 and a matching working OpenCanopy driver and Resources directory. Keep the existing theme intact; make a separate copy of a complete working theme at `EFI/OC/Resources/Image/DeskCJ/NitroAurora`.
2. Overlay the five files below on that copy; preserve the other mandatory system icons, fonts and label resources.
3. In your existing `config.plist` (do not replace the entire file), use the following tested settings for `Misc -> Boot`.

| Key | Value |
| --- | --- |
| PickerMode | External |
| PickerVariant | `DeskCJ\NitroAurora` (one backslash) |
| PickerAttributes | 144 (tested on this specific configuration; retain or review your own attributes) |
| ShowPicker | true |
| Timeout | 15 |
| LauncherOption | Disabled (for the alternative UEFI entry below) |

4. Validate with the exact matching `ocvalidate` release. A validation pass checks config structure, not all firmware or hardware behavior.
5. In the picker, the visible cyan selection frame remains. The arrow artwork is transparent. Use keyboard arrows then **Enter**, or the native OpenCanopy double-click action on a system tile. This modifies artwork, not single-click behavior.

### Overlay file verification

| File | Bytes | SHA-256 |
| --- | ---: | --- |
| `Apple.icns` | 10,561 | `487315f43425ba2b5128e537dba51f32dd25297b2993a064be355f94bebf6dfa` |
| `Selector.icns` | 314 | `0ceae71669da6594cbea9325f03388e9f7c2b14e47fc0e0f91e31e8b6fda5c96` |
| `Windows.icns` | 10,078 | `3c6a955450fea060e7a9f2eef99f3abf6a0747fd80f91099da3945c508613d62` |
| `Selected.icns` | 5,656 | `061f7b64d483d5d31792d909b8ad82be95fc30bb3ba131a58a4a737d1dbd5d6b` |
| `Background.icns` | 862,167 | `272b703e1c021541d025bdeaa9d1eb6cccd0cfcaab3fe55f20c32685023928be` |

## Observed Acer BIOS setup issue and workaround

On this particular computer, the firmware's setup screen froze at the Acer logo when entering with F2 or by requesting firmware setup from Windows. F12 still displayed the boot menu. The EFI files and both system partitions were intact.

The original OpenCore entry was created using `Misc -> Boot -> LauncherOption = Short`, pointed directly at `\EFI\OC\OpenCore.efi`, and was in the UEFI BootOrder. Reading the boot variables showed a structurally valid path. Removing **only that OpenCore firmware boot entry** while keeping Windows Boot Manager first restored F2. No BIOS firmware flash, firmware reset, partition change or Windows bootloader overwrite was required. This establishes the association on the tested machine, not the underlying firmware defect or a universal fix.

### Alternative launch path

The tested alternative keeps the Microsoft loader and standard fallback boot file unchanged.

1. Back up the existing EFI, BCD and UEFI boot entries. Verify the Windows Boot Manager points to `\EFI\Microsoft\Boot\bootmgfw.efi` and that a tested recovery USB is available.
2. Disable automatic OpenCore entry registration by setting `LauncherOption=Disabled`; keep all other hardware and boot configuration settings intact and validate with matching ocvalidate.
3. Only after identifying the exact offending OpenCore entry, remove that entry from the firmware boot list. On Windows, an administrator can inspect entries with `bcdedit /enum firmware /v`. Never delete Windows Boot Manager, network/USB entries, an unknown entry, or the EFI partition. Do not blindly reuse another laptop's GUID.
4. From the official, matching OpenCore release, copy its original bootstrap `X64/EFI/BOOT/BOOTx64.efi` to a **new** path on the same system EFI partition: `\EFI\BOOT\OpenCoreLauncher.efi`. Do not overwrite the existing `BOOTx64.efi` or Microsoft loader.
5. Using a capable UEFI boot-entry tool, register the verified new file path on the correct EFI partition under the name **OpenCore Launcher** as a separate entry. Keep Windows Boot Manager accessible and first initially. On the test machine a new, valid HD/file-path firmware entry was registered; the original entry was absent. This is an advanced firmware operation, not a universal copy/paste recipe. A firmware menu may display a different order than the OS.
6. Verify F2 first, then F12 and the picker, and boot both operating systems. Only change persistent startup priority after all recoverability checks pass.

### Verification status

| Check | Status |
| --- | --- |
| F2 after removing the original entry | ✅ BIOS opened |
| F2 with new alternative entry present | ✅ BIOS opened |
| F12 selection of OpenCore Launcher | ✅ Entry listed and picker displayed |
| Dark v2 visual overlay | ✅ Observed on physical laptop; graphite tile and hidden arrow |
| Both loaders and existing Windows files preserved | ✅ File hashes verified prior to reboot |
| Matching ocvalidate | ✅ Passed |
| Normal automatic menu on restart | ✅ Confirmed with v3; cold power-cycle regression still pending |
| Fresh macOS boot through alternative entry | ✅ Confirmed in subsequent v3 hardware tests |

To roll back, boot Windows directly, restore your original backed-up EFI configuration or disable only the new launcher entry as appropriate. Keep your recovery USB available. Never reset firmware settings or flash BIOS just because the picker is not shown.

Sources: [OpenCore 1.0.8](https://github.com/acidanthera/OpenCorePkg/releases/tag/1.0.8), [OpenCore documentation](https://github.com/acidanthera/OpenCorePkg/blob/master/Docs/Configuration.tex), [OpenCanopy icon requirements](https://github.com/acidanthera/OpenCorePkg/blob/master/Docs/Flavours.md), [Acer community report of a similar dual-boot setup symptom](https://community.acer.com/en/discussion/617746/cant-access-uefi-after-installing-linux-dual-boot) (anecdotal, not an official fix).
