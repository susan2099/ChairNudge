# Troubleshooting

Start with the serial monitor at 115200 baud. Close it before uploading again.

| What you see | What to try |
| --- | --- |
| Build can't find `secrets.h` | Copy `include/secrets.example.h` to `include/secrets.h`. Build from the folder containing `platformio.ini`. |
| No serial port or upload stuck on `Connecting...` | Try a USB data cable and run `pio device list`. If the port appears but upload stalls, try holding **BOOT** when upload starts. |
| `MPU-6050 not found at 0x68` | Unplug USB and check the [wiring](../README.md#wire-the-kit). |
| Wi-Fi won't connect | Check the 2.4 GHz network name and password. Try a known-good hotspot if needed. |
| POST returns `401` or `403` | Check that the endpoint, instance ID, and token belong to the same stack and the token has `metrics:write`. |
| POST returns `429`, `-11`, or `-1` | These mean throttling, a read timeout, or a connection failure, respectively. Check Grafana's ingestion limits for `429`. For the negative codes, try a different network. |
| Serial shows `204`, but the graph is empty | Check the Prometheus source and time range. Run `chair_state` without the device filter to see which IDs are reporting. |
| Chair stays at `SITTING` after you stand | Let the cushion settle. A light tap may trigger a new tilt check. If it's still stuck, check the mount and reset with the chair empty. Resetting clears the timer. |
| Buzzer is silent | Check that the timer has elapsed and the passive piezo is connected to GPIO27 and GND. |

If a board goes missing or its token leaks, revoke the token in Grafana. Put a new write token in `secrets.h`, reflash the boards that used it, and check for HTTP `204` again.
