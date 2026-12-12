# Test plan

Use the [setup steps](../README.md) first. Note the firmware commit and device ID so you can match the serial logs to Grafana.

| Test | What to do | What to expect |
| --- | --- | --- |
| Build | In a fresh clone, copy the example secrets file and run `pio run -e esp32dev`. | The build succeeds with placeholder values. |
| Boot and upload | Add real test credentials, flash, and reset with the chair empty. | Wi-Fi connects and an empty reading gets HTTP `204`. |
| Sit and stand | Sit still, stand up, and give the cushion time to settle. Repeat three times. | Serial prints `SITTING` then `EMPTY`. Grafana shows 0 → 1 → 0. |
| Bump the chair | Lightly bump the empty chair and let it settle in the same position. | The state stays empty. |
| Buzzer and reset | Sit until the buzzer sounds. Stand until serial says `EMPTY`, then sit back down before the reset time. Stand again for a full break. | The buzzer stops when you stand and resumes if you sit back down too early. After the full break, the buzzer waits for a new sitting interval. |
| Wi-Fi recovery | Turn off the test hotspot briefly, then turn it back on. | Uploads resume with `204`. Missed readings leave a gap, and local detection may be delayed during retries. |

For a quick buzzer test, use a temporary build with `DEFAULT_SIT_TIME` set to `120000UL` and `DEFAULT_STAND_TIME` set to `30000UL` in [OccupancyTimer.h](../lib/OccupancyTimer.h). Reflash the original build afterward.
