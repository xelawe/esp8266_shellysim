
// Setup everything to make the webserver work.
void setup(void) {
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);   // turn the LED on (HIGH is the voltage level)

  delay(3000);  // wait for serial monitor to start completely.

  // Use Serial port for some trace information from the example
  Serial.begin(115200);
  Serial.setDebugOutput(false);

  TRACE("Starting SheyllSim...\n");

  setup_wifi();

  digitalWrite(LED_BUILTIN, LOW);   // turn the LED on (HIGH is the voltage level)

  setup_mqtt();

//  setup_ntp();

  setup_http();

  digitalWrite(LED_BUILTIN, HIGH);    // turn the LED off by making the voltage LOW
}  // setup


// run the server...
void loop(void) {
  check_mqtt();

  server.handleClient();
}  // loop()
