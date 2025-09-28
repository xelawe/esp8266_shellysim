

void callback(char* topic, byte* payload, unsigned int length) {
  //String messageTemp;

  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  for (int i = 0; i < length; i++) {
    //messageTemp += (char)message[i];
    Serial.print((char)payload[i]);
  }
  Serial.println();

  gv_apower = (int)payload_to_float( payload, length);

}


float payload_to_float( byte* payload, unsigned int length) {

  float lv_float = 0;
  float lv_fact = 0;
  float lv_sign = 1;

  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println("");

  for (int i = 0; i < length; i++) {

    switch (payload[i]) {
      case 45: //"-"
        lv_sign = -1;
        break;

      case 46: // "."
        lv_fact = 1;
        break;

      default:
        lv_float = (lv_float * 10) + payload[i] - 48;
        lv_fact = lv_fact * 10;
        break;
    }

  }

  if (lv_fact > 0) {
    lv_float = lv_float / lv_fact;
  }

  lv_float = lv_float * lv_sign;

  Serial.println(lv_float);

  return lv_float;
}


void pub_info2( ) {
  String lv_clientname;
  char lv_clientnamec[40];

  lv_clientname = mqtt_clientname;
  lv_clientname.toCharArray(lv_clientnamec, sizeof(lv_clientnamec));

  char buffer[256];
  StaticJsonDocument<200> jsondoc;
  jsondoc["Hostname"]  = mqtt_clientname;
  jsondoc["IPAddress"] = WiFi.localIP().toString();
  jsondoc["BSSID"] = WiFi.BSSIDstr();

  int n  = serializeJson(jsondoc, buffer);


  //  client.publish(mqtt_GetTopic_P(gv_mqtt_ptopic, mqtt_pre_tele, lv_clientnamec, (PGM_P)F("INFO2")), buffer, true);
  client.publish("shellysim/tele/INFO2", buffer);
}

void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Create a random client ID

    // Attempt to connect
    if (client.connect(mqtt_clientname , mqtt_user, mqtt_pass, "shellysim/tele/LWT", 0, true, "offline")) {
      Serial.println("connected");
      
      // Once connected, publish an announcement...
      client.publish("shellysim/tele/LWT", "online", true);
      pub_info2( );
      
      // ... and resubscribe
      client.subscribe("shellysim/cmnd/apower");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      // Wait 5 seconds before retrying
      delay(5000);
    }
  }
}


void setup_mqtt() {
  TRACE("Setup mqtt...\n");

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);

}

void check_mqtt() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}
