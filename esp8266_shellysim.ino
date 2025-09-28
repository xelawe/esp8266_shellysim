// @file WebServer.ino
// @brief Example implementation using the ESP8266 WebServer.
//
// See also README.md for instructions and hints.
//
// Changelog:
// 21.07.2021 creation, first version

#include <Arduino.h>

#include "cy_wifi_cfg.h"


#include <ESP8266WebServer.h>
//#include <FS.h>        // File System for Web Server Files
//#include <LittleFS.h>  // This file system is used.

// local time zone definition (Berlin)
#define TIMEZONE "CET-1CEST,M3.5.0,M10.5.0/3"
// name of the server. You reach it using http://webserver
#define HOSTNAME "shellysim"
// need a WebServer for http access on port 80.
ESP8266WebServer server(80);

// mark parameters not used in example
#define UNUSED __attribute__((unused))

// TRACE output simplified, can be deactivated here
#define TRACE(...) Serial.printf(__VA_ARGS__)


int gv_apower = 40;

// ===== Simple functions used to answer simple GET requests =====

// This function is called when the Shelly service was requested.



void handleShelly() {
  String result;

  result += "{";
  result += "\"ble\":{},\"cloud\":{\"connected\":false}";
  result += ",";
  //,"mqtt":{"connected":true}
  //,"plugs_ui":{}
  result += "\"switch:0\":{\"id\":0, \"source\":\"init\", \"output\":true, \"apower\":";
  result += (int)(gv_apower); //"40.0";
  result += ", \"voltage\":234.3, \"current\":0.055, \"aenergy\":{\"total\":1787.013,\"by_minute\":[25.160,75.913,75.480],\"minute_ts\":1758374839},\"temperature\":{\"tC\":39.7, \"tF\":103.5}}";
  //,"sys":{"mac":"A0A3B3675CC4","restart_required":false,"time":"15:27","unixtime":1758374840,"uptime":251222,"ram_size":234728,"ram_free":160672,"fs_size":458752,"fs_free":98304,"cfg_rev":18,"kvs_rev":2,"schedule_rev":0,"webhook_rev":0,"available_updates":{"stable":{"version":"1.3.3"}}},"wifi":{"sta_ip":"192.168.2.137","status":"got ip","ssid":"cytronI","rssi":-43},"ws":{"connected":false}}
  result += "}";
  //,"switch:0":{"id":0, "source":"init", "output":true, "apower":4.7, "voltage":234.3, "current":0.055, "aenergy":{"total":1787.013,"by_minute":[25.160,75.913,75.480],"minute_ts":1758374839},"temperature":{"tC":39.7, "tF":103.5}}

  server.sendHeader("Cache-Control", "no-cache");
  server.send(200, "application/json", result);
}  // handleShelly()
