# Firmware updates (V3.12+)

## First installation

V3.11 introduced browser-based OTA with Arduino-ESP32's `default.csv` partition table. If V3.11 is already running with that layout, upload the V3.12 `firmware.bin` from its existing web UI. Older firmware or a different partition table requires USB flashing once. Do not erase NVS if you want to retain settings.

Each app slot is 0x140000 bytes (1,310,720 bytes, 1.25 MiB). Both the build workflow and the device check the image fits.

## Manual GitHub updates

1. Open the clock's web UI and click **Check for updates on GitHub**.
2. The clock briefly displays an update notice and reboots into maintenance mode. The browser reconnects to the same address and checks once in response to your request. If necessary, reopen the clock page and click Check for updates.
3. Review the installed version, latest stable release and notes. Select **Install update** or **Return to clock**.
4. Keep the browser open and power connected. Download progress is shown in the browser. The inactive app slot is written in small chunks and the GitHub SHA-256 asset digest is verified before activating it.
5. On success, the clock reboots normally. If the download or verification fails, the original boot image remains selected. Retry the check or return to the clock.

No scheduled checks or automatic installations are performed. The CRT video is intentionally OFF during maintenance: the normal composite double framebuffer leaves too little contiguous heap for TLS. The one-shot maintenance marker is cleared on entry. A power cycle or ten minutes of maintenance inactivity returns to the normal clock. Do not power cycle while writing firmware.

HTTPS uses trusted public CA roots and requires synchronized time. No insecure fallback or GitHub token is used. Only public stable releases from this repository with a strictly newer numeric version, a `firmware.bin` asset and GitHub's SHA-256 digest are eligible. If the GitHub CA changes, update the CA header using the local upload fallback.

## Publishing releases

- Keep `FIRMWARE_VERSION` in `src/main.cpp` in sync with the release tag (for example, `v3.12.0`).
- Publish a stable release from the intended commit. GitHub Actions builds the pinned ESP32 PlatformIO environment, verifies the version and image size, then attaches `firmware.bin` to that release. Allow the workflow to finish before checking from the clock.
- The workflow also builds pull requests without publishing anything. Experimental/prerelease releases are not offered to the device.

## Local upload fallback

Build with `pio run -e esp32dev`. In the normal web UI, choose `.pio/build/esp32dev/firmware.bin` and upload. The current CRT image freezes while flash is written. WiFi credentials and `retroclock` preferences are stored separately and preserved.

## Recovery and limitations

OTA replaces only the inactive application partition, not the partition table or bootloader. Failed or incomplete downloads are not activated. Automatic post-boot rollback is not guaranteed by the pinned Arduino bootloader; USB remains the recovery method for a valid image that crashes after activation. Do not expose the clock's unauthenticated LAN web UI directly to the internet. The GitHub update POST routes require a custom request header to reduce cross-site request risks, not to authenticate LAN users.

Hardware verification of TLS heap, certificate chains, CRT restart behavior and power-loss recovery is required before treating a release as production-ready.
