// Copyright (c) 2025 Shobhit Aggarwal
// SPDX-License-Identifier: BSD-3-Clause
//
// This file, or portions of it, authored by Shobhit Aggarwal
// are released under the BSD 3-Clause License.
// Full license text available at:
//     https://opensource.org/licenses/BSD-3-Clause
//
// Author: Shobhit Aggarwal

#ifndef OTAHELPER_H
#define OTAHELPER_H

#include <WiFi.h>
#include <ESPmDNS.h>
#include <NetworkUdp.h>
#include <ArduinoOTA.h>

#define OTA_TIMEOUT 30000 // Use -1 for infinite timeout
#define OTA_HOSTNAME "" // Leave empty for default hostname esp3232-[MAC]
#define OTA_PASSWORD "admin"

class OTAHelperClass {
  public:
    void setupOTA(char const* ssid, char const* password);
    void handleOTA();
    String getMacAddress() { return _macAddress; }
    String getIPAddress() { return _ip.toString(); }
  private:
    // WiFiClass _wifi;
    // ArduinoOTAClass _arduinoOTA;
    IPAddress _ip;
    String _macAddress;
};

extern OTAHelperClass OTAHelper;

#endif // OTAHELPER_H