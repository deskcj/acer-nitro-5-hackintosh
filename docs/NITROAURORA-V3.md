# NitroAurora v3 — minimal OpenCanopy picker

**Hardware-tested on Acer Nitro 5 AN515-55, OpenCore 1.0.8, 26 December 2026.**

<img src="../assets/nitroaurora-v3-on-acer.jpg" alt="Real Acer Nitro 5 showing NitroAurora v3, Windows selected and 14-second countdown" width="620" />

This is a photograph of the actual laptop running the final picker, not a mockup.

## What's new

- Minimal blue/graphite UI: Windows and macOS tiles, selected outline, clear countdown capsule and shutdown/restart buttons. No heading, footer, launch arrow or progress bar.
- Uses the stock picker timeout (15 seconds in our configuration); navigating with the arrow keys cancels it.
- Remembers the last eligible internal Windows/macOS entry selected for launch, across subsequent picker sessions. This is **last selected for launch**, not proof that the OS completed boot.
- Private, one-byte, nonvolatile UEFI variable `DeskCJLastBoot`, accessible during boot services only. The code writes only when the choice changes, and does not alter firmware BootOrder, BootNext or boot entries.
- Restricted to the exact `DeskCJ\NitroAurora` theme. Excludes external, generic, recovery/installer, custom and ambiguous entries. Invalid state or a firmware variable error falls back to stock behavior.

NitroAurora v3 is a custom **OpenCanopy modification** based on Acidanthera's OpenCore; it is not an independently written bootloader. OpenCore remains responsible for loading the operating systems.

## Source and artwork

- [OpenCanopy source patch](../nitroaurora/v3/NitroAurora-v3-minimal.patch)
- [Source build and testing notes](../nitroaurora/v3/README.md)
- [Theme assets](../themes/NitroAurora-v3/)
- [Legacy v2 theme and Acer F2 workaround](BOOT-PICKER.md)

The supplied assets and patch are not a bootable EFI. No Apple OS image, Windows boot files, proprietary firmware, actual machine configuration or compiled third-party drivers are redistributed.

## Test results

| Check | Result |
|---|---|
| X64 RELEASE build / PE subsystem / artwork dimensions | ✅ Verified |
| QEMU/OVMF: real UEFI GUI and visible countdown | ✅ Verified |
| QEMU: arrow cancels timeout; menu stays after 17 seconds | ✅ Verified |
| QEMU: last macOS then Windows remembered on warm restarts | ✅ Verified |
| QEMU: restart and shutdown events | ✅ Verified |
| Acer: two icons, pill countdown and final artwork | ✅ Photographed |
| Acer: macOS and Windows booted through launcher | ✅ Both confirmed |
| Acer: last macOS, then Windows automatically selected | ✅ Confirmed by operator |
| Acer: Windows starts when countdown expires | ✅ Confirmed |
| Acer: normal restart enters picker without F12 | ✅ Confirmed |
| Acer: EFI FAT32 and matching ocvalidate | ✅ Passed before and after overlay |
| Acer: Windows loader, OpenCore binary and config unchanged | ✅ Verified by SHA-256 |
| Acer: physical shutdown/restart controls and cold-cycle regression | ⏳ VM tested; repeat hardware test pending |
| macOS graphics | ⚠️ Occasional duplicated Apple logo during startup; desktop renders normally afterwards. Internal screen blanked once at 144 Hz; 60 Hz restored it. |

On the tested computer the existing, separately registered OpenCore Launcher was placed first **only after** confirming both OS boots and remembering the last selection. Windows Boot Manager remains accessible through F12. The picker itself does not modify persistent boot order.

## Installation guidance

For the full setup from Windows/USB through macOS and NitroAurora, read the [step-by-step installation guide](../INSTALL.md#7-install-our-nitroaurora-v3-picker) or [Russian instructions](INSTALL-RU.md).

1. Keep a complete, verified EFI backup and a known working fallback/recovery medium. This is an experimental modification; test on separate removable media first.
2. Start from a working OpenCore 1.0.8 installation with a complete compatible theme/resources tree at `EFI/OC/Resources/Image/DeskCJ/NitroAurora`. The old v2 assets remain available; v3 supplies the updated background and power icons.
3. Build the matching OpenCanopy driver using the patch. On a **backup copy**, overlay the v3 artwork and modified `EFI/OC/Drivers/OpenCanopy.efi`. Do not overwrite unrelated drivers, configuration, Microsoft loader or fallback EFI file. The old v2 Apple/Windows, Selected and transparent Selector artwork remains compatible.
4. Use `PickerMode=External`, `PickerVariant=DeskCJ\NitroAurora`, `ShowPicker=true`, `Timeout=15`. Keep the machine's validated hardware configuration. The test machine also uses `HideAuxiliary=true` and an ASCII `.contentVisibility` file containing `Auxiliary` for the existing fallback EFI entry; this only hides that auxiliary item and is not needed universally. Never remove that fallback file.
5. Validate the config with matching ocvalidate. Confirm that Windows and macOS launch, that the picker remembers each, and that the Windows Boot Manager is still independently available. Only then consider prioritizing the launcher, following the existing [Acer recovery notes](BOOT-PICKER.md).

**Rollback:** restore only the changed driver and artwork from the verified backup. If automatic startup fails, choose Windows Boot Manager from F12 and restore the previous ordering. Do not flash/reset firmware or alter partitions merely to change the picker.

The software and graphics are supplied as-is. Compatibility is not guaranteed. Trademarks identify their respective operating systems. See the upstream OpenCore licence and [licensing notes](../nitroaurora/v3/README.md).
