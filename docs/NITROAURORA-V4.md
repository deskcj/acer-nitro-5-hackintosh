# NitroAurora v4 — Sapphire Bloom

**29 December 2026 — OpenCore 1.0.8, X64 RELEASE.**

[Download the ZIP](../nitroaurora/v4/NitroAurora-v4-SapphireBloom.zip) · [Source and build instructions](../nitroaurora/v4/BUILD-AND-TEST.md) · [Previous hardware-tested v3](NITROAURORA-V3.md)

## Changes
- Sapphire-blue glass UI with Windows 11 and macOS Sequoia tiles; no extra branding.
- One mouse click (matching down + release) boots the selected eligible internal OS. Enter and keyboard navigation continue to work; keyboard navigation cancels the countdown.
- Circular live countdown, small native-size footnote, labeled Shutdown/Restart controls.
- Remembers the last eligible OS; ordinary recovery/tool/external entries retain stock behavior.

## Verification
| Check | Result |
|---|---|
| Full upstream OpenCorePkg DSC X64 RELEASE | Pass |
| Host helper tests, 8,520,192 monotonic arc comparisons | Pass |
| BaseTools regression, 303 tests | Pass |
| QEMU/OVMF 1920×1080, both synthetic Windows/macOS entry stubs | Pass |
| QEMU Enter, last-OS persistence, countdown, reset and shutdown | Pass |
| Acer deployment, eight SHA-256 readbacks | Pass |
| 436 original EFI files backed up and verified; remaining EFI unchanged | Pass |
| Matching ocvalidate 1.0.8, FAT32 scan, firmware entries unchanged | Pass |
| Physical reboot with v4 / actual Windows and macOS boot | Pending |

The first image on the repository is a generated illustration. The QEMU screenshot is actual test evidence. No physical v4 boot is claimed.

## Install and roll back
1. Use a known-working **OpenCore 1.0.8** installation; preserve a complete bootable recovery USB and independent Windows Boot Manager. Do not replace an entire EFI with this overlay.
2. Back up the EFI and verify all hashes. First test on a separate USB EFI with a complete set of OpenCanopy resources; use the existing variant `DeskCJ\NitroAurora`.
3. Extract the archive. Copy **only the eight files under EFI/** over the matching paths on the test EFI; retain all fonts, existing resources and config.plist. Verify the SHA-256 values in the included manifest and run ocvalidate for 1.0.8.
4. Test both actual OSes, timer and power controls, and keep the working fallback. Only after this, update a backed-up live EFI. If any regression occurs, boot independent Windows Boot Manager or the recovery USB and restore the previous eight files.
5. Do not modify disk partitions, boot order, Windows or macOS boot loaders or firmware for this theme.

**ZIP SHA-256:** `585fab76385e7955e91042ce8c55df65c1bdea8bc79d673afeb6e497806062be`

**Modified OpenCanopy.efi SHA-256:** `67ccfeb86f23bfb2ee5df9675ecc30c81976836e3cea96a01f2fbd3083b6da16`

The ZIP contains the same eight installed files; oversized screenshots are provided separately. Code and binary include the upstream [BSD notice](../nitroaurora/v4/LICENSE-OpenCore.txt). No macOS, proprietary firmware, third-party hardware drivers, machine identifiers or Windows boot files are included.
