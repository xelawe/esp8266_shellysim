
void setup_http(){
    TRACE("Register service handlers...\n");

  //  // register some REST services
  // server.on("/rpc/Shelly.GetStatus?id=0", HTTP_GET, handleShelly);
  server.on("/rpc/Shelly.GetStatus", HTTP_GET, handleShelly);

  //  // UPLOAD and DELETE of files in the file system using a request handler.
  //  server.addHandler(new FileServerHandler());
  //
  //  // enable CORS header in webserver results
  //  server.enableCORS(true);
  //
  //  // enable ETAG header in webserver results from serveStatic handler
  //  server.enableETag(true);
  //
  //  // serve all static files
  //  server.serveStatic("/", LittleFS, "/");

  // handle cases when file is not found
  server.onNotFound([]() {

    // standard not found in browser.
    // server.send(404, "text/html", FPSTR(notFoundContent));

    handleShelly();
  });

  server.begin();
  TRACE("hostname=%s\n", WiFi.getHostname());
}
