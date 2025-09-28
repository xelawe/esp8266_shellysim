void setup_wifi() {
  // start WiFI
  WiFi.mode(WIFI_STA);
  if (strlen(wifi_ssid_i) == 0) {
    WiFi.begin();
  } else {
    WiFi.begin(wifi_ssid_i, wifi_pass_i);
  }

  // allow to address the device by the given name e.g. http://webserver
  WiFi.setHostname(HOSTNAME);

  TRACE("Connect to WiFi...\n");
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_BUILTIN, LOW);   // turn the LED on (HIGH is the voltage level)
    delay(250);
    digitalWrite(LED_BUILTIN, HIGH);    // turn the LED off by making the voltage LOW
    TRACE(".");
    delay(250);
  }
  TRACE("connected.\n");
  TRACE("");
  TRACE("IP address: ");
  Serial.print(WiFi.localIP());
  TRACE("\n");
}

void setup_ntp() {
  // Ask for the current time using NTP request builtin into ESP firmware.
  TRACE("Setup ntp...\n");
  configTime(TIMEZONE, "pool.ntp.org");
}
