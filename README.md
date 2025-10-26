# ESP32 OTA Helper

A wrapper library around ArduinoOTA to make it easier to add OTA functionality to your ESP32 projects. Simply add 2 files, and 3 lines of code to your existing sketch, and you have a fully functional OTA capable ESP32 project.

The image below illustrates the concept:

![ESP32 OTA Workflow](doc_files/ota-workflow.png)

## Instructions

### 1. Modify your Arduino Sketch

1. Add the `OTAHelper.h` and `OTAHelper.cpp` files to your project.
2. Include the `OTAHelper.h` file in your main sketch.
3. Call the `setupOTA` function with your WiFi credentials in the `setup` function.
4. Call the `handleOTA` function in the `loop` function.

<!-- > [!Note] -->
> Above steps are implemented in the provided `OTAHelperSketch` example sketch.
> You can make a copy of the `OTAHelperSketch` folder and modify the sketch as per your requirements.

### 2. Upload the Sketch via USB UART (Step 1)

1. Connect your ESP32 to your computer using a USB cable.
2. Select the appropriate board and port in the Arduino IDE.
3. Upload the sketch to your ESP32.

![Upload via USB](doc_files/uart-upload.png)

### 3. Upload the Sketch via OTA (Step 4)

1. Wait for the ESP32 to connect to your WiFi network.
2. In the Arduino IDE, go to `Tools` > `Port` and select the network port corresponding to your ESP32 device.
3. Upload the sketch again, this time it will be uploaded over-the-air (OTA).

    > [!Note]
    > It might take a few seconds for the network port to appear after the ESP32 connects to WiFi.

    ![Upload via OTA](doc_files/ota-upload.png)

4. When prompted, enter the OTA password. Default is `admin`.

    ![Enter OTA Password](doc_files/ota-password.png) 


## Advanced Configuration

You can customize a few OTA parameters by modifying the `OTAHelper.h` file:

- `OTA_TIMEOUT`: Set the timeout duration (in milliseconds) for WiFi connection attempts.
  - default is 30 seconds
  - set to `-1` for infinite retries
- `OTA_PASSWORD`: Change the default OTA password used for authentication when uploading sketch over-the-air. Default is `admin`.
- `OTA_HOSTNAME`: Set a custom hostname for your ESP32 device. Leave empty for default hostname format `esp32-[MAC]`.

## Tested Boards

- ESP32-C6-DevKitC-1 (ESP32-C6) :heavy_check_mark: