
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
// This function is called when the WebServer was requested without giving a filename.
// This will redirect to the file index.htm when it is existing otherwise to the built-in $upload.htm page
//void handleRedirect() {
//  TRACE("Redirect...");
//  String url = "/index.htm";
//
//  if (!LittleFS.exists(url)) {
//    url = "/$update.htm";
//  }
//
//  server.sendHeader("Location", url, true);
//  server.send(302);
//}  // handleRedirect()

// This function is called when the WebServer was requested to list all existing files in the filesystem.
// a JSON array with file information is returned.
//void handleListFiles() {
//  Dir dir = LittleFS.openDir("/");
//  String result;
//
//  result += "[\n";
//  while (dir.next()) {
//    if (result.length() > 4) {
//      result += ",";
//    }
//    result += "  {";
//    result += " \"name\": \"" + dir.fileName() + "\", ";
//    result += " \"size\": " + String(dir.fileSize()) + ", ";
//    result += " \"time\": " + String(dir.fileTime());
//    result += " }\n";
//    // jc.addProperty("size", dir.fileSize());
//  }  // while
//  result += "]";
//  server.sendHeader("Cache-Control", "no-cache");
//  server.send(200, "text/javascript; charset=utf-8", result);
//}  // handleListFiles()


// This function is called when the sysInfo service was requested.
//void handleSysInfo() {
//  String result;
//
//  FSInfo fs_info;
//  LittleFS.info(fs_info);
//
//  result += "{\n";
//  result += "  \"flashSize\": " + String(ESP.getFlashChipSize()) + ",\n";
//  result += "  \"freeHeap\": " + String(ESP.getFreeHeap()) + ",\n";
//  result += "  \"fsTotalBytes\": " + String(fs_info.totalBytes) + ",\n";
//  result += "  \"fsUsedBytes\": " + String(fs_info.usedBytes) + ",\n";
//  result += "}";
//
//  server.sendHeader("Cache-Control", "no-cache");
//  server.send(200, "text/javascript; charset=utf-8", result);
//}  // handleSysInfo()
