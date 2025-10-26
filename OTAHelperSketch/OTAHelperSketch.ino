#include "OTAHelper.h"

void setup() {
  Serial.begin(115200);
  OTAHelper.setupOTA("myWiFi", "myWiFiRocks!");

  // put your setup code here, to run once:

}

void loop() {
  OTAHelper.handleOTA();

  // put your main code here, to run repeatedly:

}
