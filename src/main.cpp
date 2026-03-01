#include <Arduino.h>

#ifdef ESP8266
#include <ESP8266WiFi.h>
#elif defined ESP32
#include <WiFi.h>
// #include "SPIFFS.h"
#endif
// #include "LittleFS.h" // LittleFS is declared
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <ESP8266FtpServer.h>

const char *ssid = "avg-home";
const char *password = "superodmin";

FtpServer ftpSrv; // set #define FTP_DEBUG in ESP8266FtpServer.h to see ftp verbose on serial
ESP8266WebServer server(80);

// put function declarations here:
int myFunction(int, int);

void setup()
{
  // pinMode(led, OUTPUT);
  // digitalWrite(led, 0);
  Serial.begin(115200);
  WiFi.setHostname("ESP-WEbServer");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.println("");

  // Wait for connection
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  /////FTP Setup, ensure SPIFFS is started before ftp;  /////////

  /////FTP Setup, ensure SPIFFS is started before ftp;  /////////
#ifdef ESP32 // esp32 we send true to format spiffs if cannot mount
  if (SPIFFS.begin(true))
  {
#elif defined ESP8266
  if (SPIFFS.begin())
  // if (LittleFS.begin())
  {
#endif
    Serial.println("SPIFFS opened!");
    ftpSrv.begin("esp8266", "esp8266"); // username, password for ftp.  set ports in ESP8266FtpServer.h  (default 21, 50009 for PASV)
  }

  // if (MDNS.begin("esp8266")) {
  //   Serial.println("MDNS responder started");
  // }

  // put your setup code here, to run once:
  // int result = myFunction(2, 3);
}

void loop()
{
  ftpSrv.handleFTP();
}

// put function definitions here:
int myFunction(int x, int y)
{
  return x + y;
}