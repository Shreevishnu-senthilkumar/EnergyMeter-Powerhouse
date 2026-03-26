#include <WiFi.h>
//#include <HTTPClient.h>
#include <PubSubClient.h>

#include "Get_data.h"
#include "Values.h"

// Wi-Fi credentials
String SSID = "POWERHOUSE";
String PASS = "55005500";

// -------- MQTT --------
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* topic = "bits/pump/data";
const char* client_id = "ESP32_CLIENT";

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// SERVER URL
#define SERVER_URL

// -------- DEVICES --------
modb dev7(7, SERVER_URL + "107,");
modb dev8(8, SERVER_URL + "108,");
modb dev9(9, SERVER_URL + "109,");
modb dev10(10, SERVER_URL + "110,");
modb dev11(11, SERVER_URL + "111,");
modb dev16(16, SERVER_URL + "116,");
modb dev17(17, SERVER_URL + "117,");
modb dev18(18, SERVER_URL + "118,");
modb dev19(19, SERVER_URL + "119,");
modb dev22(22, SERVER_URL + "122,");
modb dev23(23, SERVER_URL + "123,");
modb dev24(24, SERVER_URL + "124,");
modb dev25(25, SERVER_URL + "125,");
modb dev26(26, SERVER_URL + "126,");
modb dev27(27, SERVER_URL + "127,");
modb dev28(28, SERVER_URL + "128,");
modb dev29(29, SERVER_URL + "129,");
modb dev30(30, SERVER_URL + "130,");
modb dev31(31, SERVER_URL + "131,");
modb dev32(32, SERVER_URL + "132,");
modb dev33(33, SERVER_URL + "133,");
modb dev34(34, SERVER_URL + "134,");
modb dev35(35, SERVER_URL + "135,");
modb dev36(36, SERVER_URL + "136,");
modb dev37(37, SERVER_URL + "137,");
modb dev38(38, SERVER_URL + "138,");
modb dev39(39, SERVER_URL + "139,");
modb dev40(40, SERVER_URL + "140,");
modb dev41(41, SERVER_URL + "141,");
modb dev42(42, SERVER_URL + "142,");
modb dev43(43, SERVER_URL + "143,");
modb dev44(44, SERVER_URL + "144,");
modb dev51(51, SERVER_URL + "151,");
modb dev52(52, SERVER_URL + "152,");
modb dev53(53, SERVER_URL + "153,");
modb dev54(54, SERVER_URL + "154,");
modb dev55(55, SERVER_URL + "155,");
modb dev56(56, SERVER_URL + "156,");
modb dev57(57, SERVER_URL + "157,");
modb dev58(58, SERVER_URL + "158,");
modb dev59(59, SERVER_URL + "159,");
modb dev61(61, SERVER_URL + "161,");
modb dev62(62, SERVER_URL + "162,");
modb dev63(63, SERVER_URL + "163,");

// Device array
modb devices[] = {
  dev7, dev8, dev9, dev10,
  dev11, dev16, dev17, dev18,
  dev19, dev22, dev23, dev24,
  dev25, dev26, dev27, dev28,
  dev29, dev30, dev31, dev32,
  dev33, dev34, dev35, dev36,
  dev37, dev38, dev39, dev40,
  dev41, dev42, dev43, dev44,
  dev51, dev52, dev53, dev54,
  dev55, dev56, dev57, dev58,
  dev59, dev61, dev62,
  dev63
};

// ---------- MQTT ----------
void setup_mqtt()
{
  mqttClient.setServer(mqtt_server, mqtt_port);

  while (!mqttClient.connected())
  {
    Serial.println("Connecting MQTT...");

    if (mqttClient.connect(client_id))
    {
      Serial.println("MQTT Connected");
    }
    else
    {
      Serial.print("Failed, rc=");
      Serial.println(mqttClient.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(9600);

  WiFi.begin(SSID, PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  setup_mqtt();   
}

void loop() {

  if (!mqttClient.connected())
  {
    setup_mqtt();
  }

  mqttClient.loop();

  for (int i = 0; i < 49; i++) {

    if (i >= 0 && i <= 31) {
      devices[i].load_data();
    } 
    else if (i >= 31 && i <= 44) {
      devices[i].load_data1();
    } 
    else {
      devices[i].load_data2();
    }

    while (WiFi.status() != WL_CONNECTED) {
      delay(1000);
      Serial.println("Reconnecting WiFi...");
      WiFi.begin(SSID, PASS);
    }

    //devices[i].push_data();          // HTTP
    devices[i].publish_data(topic);  // MQTT

    delay(200);
  }
}