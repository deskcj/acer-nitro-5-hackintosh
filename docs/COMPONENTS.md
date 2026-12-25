# Driver and component sources

Versions below were observed in the installed backup's kext metadata; an empty version is labelled unknown. Each project is independent, and its own licence applies. Download releases from the original authors, not from third-party repacks.

| Component | Recorded version | Original project |
|---|---|---|
| OpenCore BOOTx64.efi, OpenCore.efi, UEFI drivers/tools | 1.0.8 | [OpenCorePkg](https://github.com/acidanthera/OpenCorePkg/releases/tag/1.0.8) |
| OpenCore picker resources | Snapshot varies | [OcBinaryData](https://github.com/acidanthera/OcBinaryData) |
| Model-specific SSDT files and USB map | Original Acer EFI | [Wissem Ben](https://github.com/iwissemben/Hackintosh-Opencore-Acer-Nitro-5-AN515-55-51QY) |
| AMFIPass.kext | 1.4.1 | [Original release project](https://github.com/bluppus20/AMFIPass/releases) |
| AppleALC.kext | 1.9.5 | [Acidanthera](https://github.com/acidanthera/AppleALC/releases) |
| BlueToolFixup.kext | 2.7.1 | [BrcmPatchRAM](https://github.com/acidanthera/BrcmPatchRAM/releases) |
| BrightnessKeys.kext | unknown | [Acidanthera](https://github.com/acidanthera/BrightnessKeys/releases) |
| ForbiddenItlwm.kext | 0.8.0 (build unspecified) | [retropineaple](https://github.com/retropineaple/ForbiddenItlwm/releases) |
| IntelBluetoothFirmware.kext, IntelBTPatcher.kext | 2.4.0 | [OpenIntelWireless](https://github.com/OpenIntelWireless/IntelBluetoothFirmware/releases) |
| Lilu.kext | 1.7.1 | [Acidanthera](https://github.com/acidanthera/Lilu/releases) |
| RealtekRTL8111.kext | 2.5.0 | [Mieze](https://github.com/Mieze/RTL8111_driver_for_OS_X/releases) |
| SMCBatteryManager.kext, SMCProcessor.kext, SMCSuperIO.kext, VirtualSMC.kext | 1.3.7 | [VirtualSMC](https://github.com/acidanthera/VirtualSMC/releases) |
| USBToolBox.kext | unknown | [USBToolBox](https://github.com/USBToolBox/kext/releases) |
| UTBMap.kext | 1.1 | Model-specific USB map from the Acer source or regenerate with [USBToolBox](https://github.com/USBToolBox/tool) |
| VoodooI2C.kext | 2.9.1 | [VoodooI2C](https://github.com/VoodooI2C/VoodooI2C/releases) |
| VoodooI2CHID.kext | 1.0 | [VoodooI2C companion](https://github.com/VoodooI2C/VoodooI2CHID) |
| VoodooPS2Controller.kext | 2.3.7 | [Acidanthera](https://github.com/acidanthera/VoodooPS2/releases) |
| WhateverGreen.kext | 1.7.0 | [Acidanthera](https://github.com/acidanthera/WhateverGreen/releases) |
| itlwm.kext fallback | 2.3.0 | [OpenIntelWireless](https://github.com/OpenIntelWireless/itlwm/releases/tag/v2.3.0) |
| HeliPort fallback app | Check local hash | [OpenIntelWireless](https://github.com/OpenIntelWireless/HeliPort/releases) |
| RTX 3050 experimental kit | NullMoth 3.4.1 | [Driver release](https://github.com/nullmoth/nvidia-macos-driver/releases/tag/v3.4.1) / [1401](https://github.com/nullmoth/1401) |

The two EFI snapshots are not identical. See the config's enabled entries and [EFI-SHA256.txt](EFI-SHA256.txt) for exact original file fingerprints. Select the matching macOS-specific build where the upstream project publishes separate versions. Do not assume that a newer release matches an older configuration.

## RTX package fingerprints

The locally archived nullmoth-nvidia-3.4.1.tar.gz hash matches the original vendor checksum listing. The Mac app DMG is separately hashed in driver-sha256.txt. No GPU binaries are included. Metal 3 and HDMI at 1920 × 1080, 75 Hz were observed on this laptop on 25 December 2026. The driver is experimental; sustained stability and additional hardware configurations remain unverified. Please consult the original developer's release notes and licence.
