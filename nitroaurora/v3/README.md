# NitroAurora v3 source

Custom OpenCanopy patch, host checks and selected QEMU test scripts. BSD-3-Clause code, with [upstream OpenCore licence retained](LICENSE-OpenCore.txt). Copyright for upstream code remains with its respective owners. NitroAurora modifications: DeskCj. See [hardware verification and installation notes](../../docs/NITROAURORA-V3.md).

## Build reference

- OpenCorePkg: tag `1.0.8`, commit `6fe4d15cb66596d99d8cfedce69d8fc6dad71886`.
- Acidanthera AUDK (EDK II fork): commit `f6faced30797bfc4278f86d4b56b915b16176176`.
- Verified build used EWDK/VS2022 MSVC 14.44.35207, Windows SDK 10.0.26100.0, Python 3.12, NASM 2.16.03, X64 RELEASE.
- No prebuilt driver is included. Build from the official upstream sources. This patch does not change OpenCore.efi.

Example workflow (within a working EDK II / AUDK build environment):

```sh
git clone --branch 1.0.8 https://github.com/acidanthera/OpenCorePkg.git
cd OpenCorePkg
git apply --check /path/to/NitroAurora-v3-minimal.patch
git apply /path/to/NitroAurora-v3-minimal.patch
```

Set up the pinned AUDK tree, place the patched OpenCorePkg checkout under its workspace as `OpenCorePkg`, then configure the toolchain and BaseTools using the upstream instructions. In the configured VS2022 EDK II environment the verified build command was:

```text
build -a X64 -b RELEASE -t VS2022 -p OpenCorePkg/OpenCorePkg.dsc -m OpenCorePkg/Platform/OpenCanopy/OpenCanopy.inf -n 4
```

Expected artifact: `Build/OpenCorePkg/RELEASE_VS2022/X64/OpenCanopy.efi`. The installed/tested driver's historical SHA-256 is `b984894591071564606bc66fe276b127f814110f82077e45205127a993b36071` (131072 bytes). Rebuilding on a different toolchain or date may produce a different hash.

Host test sources are provided in `tests/`. They check the timer math and state handling under a stub UEFI environment; they do not replace boot testing. Compile from the directory containing your patched `OpenCorePkg` checkout, using the appropriate include path for the header. The QEMU scripts require a separate test VM with synthetic Windows/macOS boot stubs, OVMF and an isolated QMP endpoint on localhost. They are evidence of the original test setup, not complete standalone test infrastructure. Never attach real OS disks for this test.

The public repository retains the original licence text. Use the upstream projects' applicable terms for all dependencies. Apple and Windows icons identify the operating systems only.
