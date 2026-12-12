# ChairNudge

ChairNudge beeps when you've been sitting too long. The buzzer stops when the chair detects that it's empty. You can see the chair's state in Grafana.

Two times are configurable in [OccupancyTimer.h](lib/OccupancyTimer.h). The sitting limit is currently **45 min**, and the break needed to reset the timer is **2 min**.

## Set up

Install [PlatformIO](https://docs.platformio.org/en/stable/core/installation/index.html). If you're using the VS Code extension, run these commands in its PlatformIO terminal.

```sh
git clone https://github.com/susan2099/ChairNudge.git
cd ChairNudge
cp include/secrets.example.h include/secrets.h
```

In PowerShell, use `Copy-Item include/secrets.example.h include/secrets.h` for the last step.

## Wire the kit

Unplug the ESP32 before wiring. See the [parts list](docs/bill-of-materials.md) if you're starting from scratch.

| Part pin | ESP32 pin |
| --- | --- |
| MPU-6050 VCC | 3V3 |
| MPU-6050 GND | GND |
| MPU-6050 SDA | GPIO21 |
| MPU-6050 SCL | GPIO22 |
| MPU-6050 AD0, if exposed | GND (address `0x68`) |
| Passive piezo signal | GPIO27 |
| Passive piezo return | GND |

Fasten the sensor to the side of the seat cushion so it tilts when you sit. Plug the ESP32 into your computer with a USB data cable.

## Add your settings

Open `include/secrets.h` and fill in the quoted values. Git ignores this file.

- `WIFI_SSID` and `WIFI_PASSWORD` are for your 2.4 GHz network.
- `GRAFANA_USER` is the numeric Metrics instance ID in your stack's Prometheus details.
- `GRAFANA_URL` uses the same host as the Remote Write Endpoint. Replace its path with `/api/v1/push/influx/write`. [Grafana setup](https://grafana.com/docs/grafana-cloud/send-data/metrics/metrics-influxdb/push-from-telegraf/)
- `GRAFANA_TOKEN` is a Grafana Cloud access token with only `metrics:write` for your stack. [Create a token](https://grafana.com/docs/grafana-cloud/platform/security-and-account-management/security-and-access/authentication-and-permissions/access-policies/create-access-policies/)
- `DEVICE_ID` can stay as `chair01`. Give each board a different ID if you're running more than one.

## Flash and try it

```sh
pio run -e esp32dev
pio device list
pio run -e esp32dev -t upload
pio device monitor -e esp32dev -b 115200
```

If more than one port appears, add `--upload-port PORT` to the upload command and `--port PORT` to the monitor command. Use the port listed for your ESP32.

1. Press **EN/RESET** with the chair empty. After Wi-Fi connects, give the chair about 10 seconds to settle. Look for `POST ... -> 204`.
2. Sit and hold still for a few seconds, then stand and wait. Serial should show `SITTING` followed by `EMPTY`.
3. In Grafana **Explore**, choose your stack's **Prometheus** data source and run `chair_state{dev="chair01"}` in **Code** mode. Set the time range to the last 15 minutes. The graph should show **0 → 1 → 0**. If you changed the device ID, use it in the query.

## Docs

- [Architecture decisions](docs/architecture-decisions.md)
- [Test plan](docs/test-plan.md)
- [Troubleshooting](docs/runbook.md)
- [Parts list](docs/bill-of-materials.md)
