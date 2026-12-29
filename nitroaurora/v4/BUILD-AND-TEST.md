# Sapphire Bloom (NitroAurora v4) engineering checkpoint

This is a replacement **OpenCanopy.efi** driver, not a new boot manager. OpenCore.efi itself is unchanged. No installed EFI, NVRAM BootOrder/BootNext, OS disks or hardware have been modified in this cloud workspace.

## Source / exact upstream
- Acidanthera OpenCorePkg tag 1.0.8, commit `6fe4d15cb66596d99d8cfedce69d8fc6dad71886`.
- Published v3 patch from deskcj/acer-nitro-5-hackintosh, then v4 changes.
- Acidanthera AUDK commit `f6faced30797bfc4278f86d4b56b915b16176176`, matching v3.
- `NitroAurora-v4-full.patch` applies directly to original OpenCorePkg 1.0.8.
- `NitroAurora-v4-from-v3.patch` applies on top of the published v3 patch. Use **only one** of these workflows.
- Verified clean application of the full patch to a pristine worktree and byte-identical changed files.

## v4 behavior
- Exact variant `DeskCJ\NitroAurora` only.
- Internal managed Windows/macOS start on mouse-up only after a real matching mouse-down; no rearm from synthetic held cursor updates, cancel when dragging outside or using keyboard. The entry must still be selected and the actual BootEntry must match. Ordinary double-click event no longer starts a normal OS before up.
- Recovery, installers, tools, generic/external/custom entries and audio assist retain stock behavior; Enter/navigation unchanged. Last-OS preference from v3 remains unchanged.
- 128 angular progress steps, based on actual monotonic countdown in nanoseconds, smooth integer anti-aliasing and numeric seconds rendered with OpenCanopy font (e.g. `8 s`). Countdown disappears immediately on stock timeout cancellation. No new timing or boot control mechanism.
- Real footer labels `Shutdown` and `Restart`, composed in memory with original icon buffers and actual expanded hit rectangles, plus native-size centered `Click to boot | Press Enter to boot` directly beneath the countdown, visible after automatic countdown cancellation. Power labels also use native-size font. Stock action functions retained. Layout falls back on small screens, alternate variants, reversed/minimal UI, failed font allocation or overlapping constraints. The timer avoids card/footer overlap.
- Version suffix suppressed for exact theme only; log levels/debug mechanisms unchanged.

## Reproduction (Linux / AUDK)
Use the upstream documentation to provision normal EDK II BaseTools with gcc, Python, NASM, iasl, make, g++, UUID headers. The test used GCC 14.2.0, NASM 2.16.03, iasl 20250404.

```bash
git clone https://github.com/acidanthera/audk.git AUDK
cd AUDK
git checkout f6faced30797bfc4278f86d4b56b915b16176176
# Obtain the exact recorded non-OpenCorePkg submodules. Do not overwrite a live checkout.
git submodule update --init --recursive --jobs 4
# Set the OpenCorePkg submodule to the exact 1.0.8 tag and apply the full patch.
git -C OpenCorePkg checkout 6fe4d15cb66596d99d8cfedce69d8fc6dad71886
git -C OpenCorePkg apply --check /path/to/NitroAurora-v4-full.patch
git -C OpenCorePkg apply /path/to/NitroAurora-v4-full.patch
make -C BaseTools -j4
source edksetup.sh
build -a X64 -b RELEASE -t GCC -p OpenCorePkg/OpenCorePkg.dsc -m OpenCorePkg/Platform/OpenCanopy/OpenCanopy.inf -n 8
```
Expected output: `Build/OpenCorePkg/RELEASE_GCC/X64/OpenCanopy.efi`.

Before the requested hint/font layout refinement, the first successful module-only build preserved mappings and PCDs of original DSC, omitted unrelated component and network/Ext4 includes; same module compile, no code stubs. Its archived artifact `NitroAurora-v4-OpenCanopy-before-hint.efi` is PE32+ EFI boot service driver, X64, 110592 bytes, SHA-256 `6168203dceac2ae239f425059b6646a9516b558a709a6a72e656884d33c33d2f`. Build log `uefi-moduleonly.log` ends Done. Temporary module-only DSC is `OpenCorePkg/NitroAuroraModuleOnly.dsc`.

## Host checks
```sh
gcc -O2 -Wall -Wextra -Werror -std=c11 -I OpenCorePkg/Platform/OpenCanopy /path/to/test_sapphire.c -o test_sapphire
./test_sapphire
```
Tests compile the exact v4 helper headers, not a reimplementation:
- seconds, ring fraction, maximum integer bounds, exact labels;
- 8,520,192 monotonic arc comparisons, cardinal points;
- allowed OS entry types, disabled alternate/theme/audio/recovery/external;
- actual down/up must match, double-click not an early launch, repeat release ignored, drag-out cancellation, synthetic down no arm, mismatched/noneligible targets inert.

BaseTools regression suite: 303 tests passed.

VM/QEMU validation completed on synthetic EFI disks, not installed Windows/macOS. See the included boot and power-control test logs and the separate v4 deployment note.

## Full upstream DSC validation (completed)
After the remaining pinned AUDK submodules were fetched, the standard unmodified `OpenCorePkg/OpenCorePkg.dsc` command above completed successfully in 38 seconds (log: `uefi-build.log`). The initial full-DSC output was byte-identical to the initial module-only build. The refined native-font hint build was then completed through the same full upstream DSC in 22 seconds, with updated source patches and artifact hash in `SHA256SUMS.txt`. The new artifact `NitroAurora-v4-OpenCanopy.efi` is a PE32+ X64 EFI boot service driver, SHA-256 `67ccfeb86f23bfb2ee5df9675ecc30c81976836e3cea96a01f2fbd3083b6da16`. Reapplied full patch to pristine worktree; all OpenCanopy files match. Host suite rerun, PASS. Timer arithmetic and input behavior unchanged.
