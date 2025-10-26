// Copyright 2024 Espressif Systems (Shanghai) PTE LTD
// Copyright 2025 Shobhit Aggarwal
//
// Portions of this file by Espressif Systems are licensed under the Apache License, Version 2.0.
// You may obtain a copy of the Apache License at:
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Portions of this file authored by Shobhit Aggarwal are licensed under the BSD 3-Clause License.
// You may obtain a copy of the BSD 3-Clause License at:
//
//     https://opensource.org/licenses/BSD-3-Clause
//
// Author: Shobhit Aggarwal

#include "OTAHelper.h"

void OTAHelperClass::setupOTA(char const* ssid, char const* password) {
  static bool setupDone = false;
  if (setupDone) {
			if(Serial) Serial.println("OTA already setup");
			return;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

	unsigned long startAttemptTime = millis();

	while (WiFi.waitForConnectResult() != WL_CONNECTED) {
		delay(5000);
		ESP.restart();
    if (OTA_TIMEOUT == -1){
      if(Serial) Serial.println("Retrying WiFi connection...");
      continue;
    }
		if (millis() - startAttemptTime > OTA_TIMEOUT) {
			if(Serial) Serial.println("Failed to connect to WiFi");
			return;
		}
	}
  _ip = WiFi.localIP();
  _macAddress = WiFi.macAddress();

  if(Serial) {
    Serial.print("Connected to WiFi. IP address: ");
    Serial.println(_ip);
    Serial.print("MAC address: ");
    Serial.println(_macAddress);
  }

  // Port defaults to 3232
  // ArduinoOTA.setPort(3232);

  // Hostname defaults to esp3232-[MAC]
  if (strlen(OTA_HOSTNAME) > 0) {
    ArduinoOTA.setHostname(OTA_HOSTNAME);
  }

  // No authentication by default
  ArduinoOTA.setPassword(OTA_PASSWORD);

  // Password can be set with it's md5 value as well
  // MD5(admin) = 21232f297a57a5a743894a0e4a801fc3
  // ArduinoOTA.setPasswordHash("21232f297a57a5a743894a0e4a801fc3");

  ArduinoOTA
    .onStart([]() {
      String type;
      if (ArduinoOTA.getCommand() == U_FLASH) {
        type = "sketch";
      } else {  // U_SPIFFS
        type = "filesystem";
      }

      // NOTE: if updating SPIFFS this would be the place to unmount SPIFFS using SPIFFS.end()
      if (Serial) Serial.println("Start updating " + type);
    })
    .onEnd([]() {
      if (Serial) Serial.println("\nEnd");
    })
    .onProgress([](unsigned int progress, unsigned int total) {
      if (Serial) Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
    })
    .onError([](ota_error_t error) {
      if (Serial) Serial.printf("Error[%u]: ", error);
      if (error == OTA_AUTH_ERROR) {
        if (Serial) Serial.println("Auth Failed");
      } else if (error == OTA_BEGIN_ERROR) {
        if (Serial) Serial.println("Begin Failed");
      } else if (error == OTA_CONNECT_ERROR) {
        if (Serial) Serial.println("Connect Failed");
      } else if (error == OTA_RECEIVE_ERROR) {
        if (Serial) Serial.println("Receive Failed");
      } else if (error == OTA_END_ERROR) {
        if (Serial) Serial.println("End Failed");
      }
    });

  ArduinoOTA.begin();	
}

void OTAHelperClass::handleOTA() {
	ArduinoOTA.handle();
}

OTAHelperClass OTAHelper;