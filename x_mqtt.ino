#include <ESP8266WiFi.h>
#include <PubSubClient.h>

#include "cy_mqtt3_cfg.h"

char* mqtt_clientname = "shellysim";

WiFiClient espClient;
PubSubClient client(espClient);
unsigned long lastMsg = 0;
#define MSG_BUFFER_SIZE  (50)
char msg[MSG_BUFFER_SIZE];
int value = 0;
