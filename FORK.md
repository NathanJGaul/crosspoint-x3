# crosspoint-x3

A personal fork of [CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader) for the
Xteink X3 (the X4 shares the image). It keeps upstream's MIT license (`LICENSE`, `licenses/`) and
follows upstream's `develop`. Nothing is sent upstream without the owner's say-so.

## Versions and releases

- Version format: `<upstream version>+x3.<n>`, for example `2.1.0+x3.1`. The version lives in
  `platformio.ini` (`[crosspoint] version`). Bump `n` for each fork release.
- A release is a GitHub release (not a prerelease) whose tag is the version, without a leading
  `v`. Publishing it runs `.github/workflows/release.yml`, which builds the `gh_release` image and
  attaches `crosspoint-<version>-x3-x4.bin` and `LICENSE`.
- Release builds keep `CROSSPOINT_SERIAL_TEST_HOOKS` (`CMD:KEY` presses over USB serial) and do
  not set `CROSSPOINT_WAIT_FOR_USB_SERIAL`.
- Every build must leave at least 500,000 bytes free in the 6,553,600-byte app slot
  (`scripts/check_app_slot.py`, run in CI and in the release workflow).

## Updating a device

On the X3: Settings, then the update entry, over any Wi-Fi. The device reads
`NathanJGaul/crosspoint-x3` releases/latest, looks for `crosspoint-<tag>-x3-x4.bin`, and installs
it when the tag is newer. `src/network/OtaVersion.h` orders versions by `major.minor.patch`, then
stable over pre-release, then the `+x3.<n>` counter (a version without the counter counts as 0).

## First install and recovery

1. Back up the full 16 MB flash first, with the device in download mode:
   `esptool --chip esp32c3 --baud 460800 read_flash 0 0x1000000 x3-backup.bin`
2. Write a release image to the first app slot and reset the OTA selector, so the bootloader
   starts the new image even after earlier over-the-air updates left app1 selected:
   `esptool --chip esp32c3 --baud 460800 write_flash 0x10000 crosspoint-<version>-x3-x4.bin`
   `esptool --chip esp32c3 erase_region 0xe000 0x2000`
3. To roll back, write the backup: `esptool --chip esp32c3 write_flash 0 x3-backup.bin`.
4. Only if the device no longer accepts a USB flash at all, see
   [docs/fix-bricked-xteink.md](docs/fix-bricked-xteink.md), which programs the flash chip with an
   external clip. It is a last resort.

A bootloader or partition-table change needs a full-image flash. Flashing is done only after a
fresh backup and with the owner's consent.

## Library loans (LCP)

Upstream's official releases carry a release key that enrols a device for LCP-protected library
loans from OPDS catalogs. Releases built here do not have that key, so a device that has not
already enrolled cannot borrow LCP titles. Everything else is unaffected.

## Keeping up with upstream

Merge upstream release tags into `develop` as merge commits. This fork's CI builds only the X3/X4
images, so other boards' builds are not checked here.

## Memory figures

Free heap, minimum free and largest block come from the serial `MEM` line (`src/main.cpp`).
Figures recorded on the device are added to this file as they are taken.
