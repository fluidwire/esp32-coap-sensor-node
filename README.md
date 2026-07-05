# esp32-coap-sensor-node — send sensor readings over CoAP (lightweight UDP)

Sample sketch for an [ESP32 dev board](https://fluidwire.com/), demonstrating **CoAP** (Constrained Application Protocol, RFC 7252) — the lightweight UDP-based alternative to MQTT and HTTP for constrained IoT devices.

## What you need

- 1x ESP32 dev board
- A reachable CoAP server (public: `californium.eclipseprojects.io`, or self-hosted)
- WiFi network

## Required libraries

Install via the Arduino IDE Library Manager:

- **CoAP simple library** by hirotakaster

Also install the **ESP32 board package** in Boards Manager if you haven't (search "esp32" by Espressif Systems).

## Setup

1. Copy `config.h.example` → `config.h`.
2. Fill in `WIFI_SSID`, `WIFI_PASSWORD`, `COAP_SERVER`, `COAP_PORT`, `COAP_RESOURCE`.
3. Open the sketch in Arduino IDE, select **Tools → Board → ESP32 Dev Module**, correct COM port.
4. Upload.
5. Open Serial Monitor at **115200 baud**.

## What it does

Every 30 seconds:

1. Reads the ESP32's internal temperature (via `temperatureRead()` — rough, meant as a placeholder).
2. Sends a **CoAP PUT** request to `COAP_RESOURCE` on `COAP_SERVER` with the value as the payload.
3. Prints the server's response (or a timeout).

## Sample output

```
[wifi] connecting to home-wifi....
[wifi] connected. IP: 192.168.1.42
[coap] PUT /test payload=51.23
[coap] response type=2 code=68
```

CoAP response codes: **68** = `2.04 Changed` (success on PUT).

## Notes

- **CoAP vs MQTT**: CoAP is UDP + request/response (like HTTP but smaller headers), MQTT is TCP + publish/subscribe. CoAP is better for constrained networks where a persistent broker connection is too heavy.
- **Confirmable vs non-confirmable**: this sample uses confirmable messages (with ACK). For fire-and-forget telemetry, use `coap.send()` with `COAP_NONCON`.
- **Discovery**: real CoAP deployments use `/.well-known/core` for resource discovery. Add a GET to that path if you want to see what resources are available on your server.

## Adapt to your sensor

Replace `readSensor()` with your actual sensor code — a `DHT22`, `BME280`, whatever. The rest of the code is protocol-only and works with any float value.

## License

MIT — see [LICENSE](LICENSE).

## Got stuck?

Drop by [fluidwire.com](https://fluidwire.com/) — happy to help.
