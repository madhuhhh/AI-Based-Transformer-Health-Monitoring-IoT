# ESP32 Firmware

This folder contains the ESP32 firmware for the transformer monitoring prototype.

## Required libraries

- WiFi
- WebServer
- LiquidCrystal_I2C
- DHT

## Before uploading

Open `transformer_monitoring.ino` and replace:

```cpp
YOUR_WIFI_SSID
YOUR_WIFI_PASSWORD
```

with your local Wi-Fi credentials.

**Never commit real Wi-Fi passwords or API keys to a public repository.**
