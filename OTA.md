# Browser OTA firmware updates

## First install

V3.11 must be flashed once over USB because older firmware does not contain the OTA web endpoint. The project pins `board_build.partitions = default.csv`, which provides two application slots.

## Future updates

1. Build normally with PlatformIO: `pio run`.
2. Open the clock web UI.
3. In **Firmware Update**, choose `.pio/build/esp32dev/firmware.bin`.
4. Upload and keep power connected.
5. The current CRT image intentionally freezes while flash is written.
6. After verification, the ESP32 reboots into the new image.

WiFiManager credentials and the `retroclock` Preferences namespace are in NVS and are preserved.

## Important

OTA only replaces an application partition. It does not update the partition table. Keep future OTA builds on an OTA-compatible partition layout unless you intentionally return to USB for a partition-table change.


## One-command WiFi update

The existing browser OTA endpoint can also be driven directly from the repo, so
you do not need to connect USB or manually choose `firmware.bin`.

Set the clock IP once:

```bash
echo 192.168.1.42 > .clock-host
```

Use the IP shown on the CRT diagnostics screen or in the web UI.

Then every future update is:

```bash
git pull
python3 tools/push_wifi.py
```

The script:

1. reads the current firmware version and OTA-slot capacity from the clock,
2. regenerates all enabled artwork themes and applies the artwork flash budgets,
3. runs `pio run -e esp32dev`,
4. checks the final `firmware.bin` against the real OTA slot with a safety margin,
5. uploads it directly to `/api/firmware` over WiFi,
6. waits for the ESP32 to reboot,
7. reports the firmware version that came back online.

You can override the saved host without editing anything:

```bash
python3 tools/push_wifi.py 192.168.1.99
```

Or use the `CRT_CLOCK_IP` environment variable.

To resend an already-built binary without rebuilding:

```bash
python3 tools/push_wifi.py --no-build
```

This intentionally reuses the firmware's existing HTTP OTA implementation
rather than adding ArduinoOTA/mDNS services to the running clock. That keeps the
normal video/WiFi runtime unchanged and avoids adding another network service
while composite scanout is active.

## V3.15 manual GitHub release updates

From the normal web UI, click **Check for updates on GitHub**. The clock reboots into maintenance mode before composite video initialization, freeing framebuffer RAM for verified HTTPS. The CRT is blank until you return to the clock or install an update; progress is displayed in the browser. No periodic checks or automatic installs. The existing local file upload and artwork tools remain available.

Only newer numeric stable versions from this repository with a firmware.bin asset, GitHub SHA-256 digest and size within the 0x140000-byte (1.25 MiB) OTA slot are eligible. The inactive slot is written in chunks and verified before it is selected. Interrupted downloads do not activate the new image; automatic post-boot rollback is not guaranteed. USB remains the recovery option for a firmware that crashes after activation. Maintenance times out after ten minutes of inactivity; the reboot marker is one-shot. Keep power connected while writing.

Publish a stable release with tag matching FIRMWARE_VERSION (e.g. v3.15.0). GitHub Actions builds, checks the slot size and attaches firmware.bin. Wait for the workflow to finish before checking. No GitHub token is needed on the clock. Hardware TLS/heap and restart testing is required. Do not expose the unauthenticated LAN web UI to the public internet.
