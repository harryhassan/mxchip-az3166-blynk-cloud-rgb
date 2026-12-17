#include <Arduino.h>
#include "AZ3166WiFi.h"
#include "OledDisplay.h"
#include "RGB_LED.h"
#include "http_client.h"

// Blynk template metadata
#define BLYNK_TEMPLATE_ID "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "LED Blink"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

// WiFi credentials
char ssid[] = "YOUR_WIFI_SSID";
char password[] = "YOUR_WIFI_PASSWORD";

// Blynk credentials
const char* token = BLYNK_AUTH_TOKEN;
const char* host = "https://blynk.cloud";

// ISRG Root X1 Certificate (replace placeholder with full PEM certificate)
const char* rootCA = R"EOF(-----BEGIN CERTIFICATE-----
MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw
TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh
cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4
WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu
ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY
MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc
h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+
0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U
A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW
T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH
B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC
B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv
KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn
OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn
jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw
qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI
rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV
HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq
hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL
ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ
3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK
NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5
ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur
TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC
jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc
oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq
4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA
mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d
emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=
-----END CERTIFICATE-----

)EOF";

RGB_LED rgbLed;

void logBoth(int line, const char* msg) {
  Serial.println(msg);
  Screen.print(line, msg, true);
}

int readSwitchV0(bool& ok) {
  ok = false;
  String url = String(host) + "/external/api/get?token=" + token + "&v0";
  Serial.println("Requesting Blynk V0...");
  Screen.print(1, "Reading V0...", true);

  HTTPClient http(rootCA, HTTP_GET, url.c_str());
  const Http_Response* response = http.send();

  if (response == NULL) {
    int err = http.get_error();
    Serial.print("Connection Error: ");
    Serial.println(err);
    Screen.print(1, ("Conn Err: " + String(err)).c_str(), true);
    return -1;
  }

  Serial.print("HTTP Status: ");
  Serial.println(response->status_code);
  Screen.print(2, ("HTTP: " + String(response->status_code)).c_str(), true);

  if (response->status_code == 200 && response->body != NULL) {
    String state = String(response->body);
    state.trim();
    Serial.print("V0 State: ");
    Serial.println(state);
    Screen.print(1, ("V0 State: " + state).c_str(), true);
    ok = true;
    return state.toInt();
  }

  return -1;
}

void showColorForOneSec(const char* name, int r, int g, int b) {
  Serial.println(name);
  Screen.print(1, "Mode: Switch ON", true);
  Screen.print(2, ("Color: " + String(name)).c_str(), true);
  rgbLed.setColor(r, g, b);
  delay(1000);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Screen.clean();
  Screen.print(0, "Blynk RGB Lab", true);
  rgbLed.setColor(0, 0, 0);

  Serial.println("Connecting to WiFi...");
  Screen.print(1, "Connecting WiFi", true);
  Screen.print(2, ssid, true);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting...");
    Screen.print(3, "Retrying...", true);
    delay(1000);
  }

  Serial.println("WiFi Connected");
  Screen.print(1, "WiFi Connected", true);

  IPAddress ip = WiFi.localIP();
  String ipStr = ip.get_address();
  Serial.print("IP Address: ");
  Serial.println(ipStr);
  Screen.print(2, ipStr.c_str(), true);

  Serial.println("Blynk RGB Sequence Ready");
  Screen.print(3, "Ready", true);
  delay(1000);
}

void loop() {
  bool ok = false;
  int v0 = readSwitchV0(ok);

  if (ok && v0 == 1) {
    // Repeat Red -> Green -> Blue -> White while switch stays ON
    while (true) {
      showColorForOneSec("Red",   255, 0,   0);
      showColorForOneSec("Green", 0,   255, 0);
      showColorForOneSec("Blue",  0,   0,   255);
      showColorForOneSec("White", 255, 255, 255);

      v0 = readSwitchV0(ok);
      if (!ok || v0 != 1) {
        break;
      }
    }
  }

  if (ok && v0 == 0) {
    rgbLed.setColor(0, 0, 0);
    Serial.println("LED OFF");
    Screen.print(1, "V0 State: 0", true);
    Screen.print(2, "LED OFF", true);
    delay(1500);
  } else if (!ok) {
    delay(2000);
  }
}
