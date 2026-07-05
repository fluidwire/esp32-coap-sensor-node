/*
 * ESP32 CoAP Sensor Node
 * -----------------------
 * Sends a sensor reading over CoAP (RFC 7252) — a lightweight UDP-based
 * protocol designed for constrained IoT devices. Publishes a value to a
 * CoAP resource on a remote server every 30 seconds.
 *
 * CoAP fits between MQTT (needs TCP + broker) and raw UDP (no reliability):
 * confirmable messages, retransmit, small headers, no persistent connection.
 *
 * Required library (install via Library Manager):
 *   - "CoAP simple library" by hirotakaster
 *
 * Board: any ESP32 dev board.
 *
 * Wiring:
 *   Onboard temperature (from the ESP32's internal sensor) — no external
 *   parts needed. Adapt readSensor() for a real sensor if you have one.
 *
 * Setup:
 *   1. Copy config.h.example to config.h and fill in your WiFi + CoAP server.
 *   2. Point COAP_SERVER at a CoAP server (Californium's plugtest server
 *      californium.eclipseprojects.io works for smoke-testing).
 *   3. Flash. Open Serial Monitor at 115200.
 *
 * Expected serial output:
 *   [wifi] connecting to <ssid>...
 *   [wifi] connected. IP: 192.168.x.x
 *   [coap] sending PUT /fluidwire/temp payload=24.51
 *   [coap] ack received (or timeout)
 *
 * (c) 2026 Fluidwire. Released under the MIT License.
 * https://github.com/fluidwire
 */

#include <WiFi.h>
#include <WiFiUdp.h>
#include <coap-simple.h>
#include "config.h"

WiFiUDP udp;
Coap coap(udp);

const uint32_t PUBLISH_INTERVAL_MS = 30 * 1000UL;

void callbackResponse(CoapPacket &packet, IPAddress ip, int port) {
  Serial.print(F("[coap] response type="));
  Serial.print(packet.type);
  Serial.print(F(" code="));
  Serial.println(packet.code);
}

void connectWiFi() {
  Serial.print(F("[wifi] connecting to "));
  Serial.println(WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println();
  Serial.print(F("[wifi] connected. IP: "));
  Serial.println(WiFi.localIP());
}

float readSensor() {
  // Replace with a real sensor read. temperatureRead() returns internal
  // temperature in Celsius (very rough).
  return temperatureRead();
}

void setup() {
  Serial.begin(115200);
  delay(200);

  connectWiFi();

  coap.response(callbackResponse);
  coap.start();
}

void loop() {
  static uint32_t lastPublish = 0;
  uint32_t now = millis();

  if (now - lastPublish >= PUBLISH_INTERVAL_MS || lastPublish == 0) {
    float value = readSensor();
    char payload[32];
    snprintf(payload, sizeof(payload), "%.2f", value);

    Serial.print(F("[coap] PUT "));
    Serial.print(COAP_RESOURCE);
    Serial.print(F(" payload="));
    Serial.println(payload);

    IPAddress serverIp;
    if (WiFi.hostByName(COAP_SERVER, serverIp) == 1) {
      coap.put(serverIp, COAP_PORT, COAP_RESOURCE, payload);
    } else {
      Serial.println(F("[coap] DNS lookup failed"));
    }

    lastPublish = now;
  }

  coap.loop();
  delay(20);
}
