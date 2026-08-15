#ifndef X5H_PRINTER_H
#define X5H_PRINTER_H

#include <Arduino.h>
#include <NimBLEDevice.h>
#include <functional>
#include "fonts.h"

// Printer dimensions specifications
#define X5H_PRINTER_WIDTH_PX 384
#define X5H_PRINTER_WIDTH_BYTES 48

// Holds state flags and status metrics received from the printer
struct X5hStatus {
  bool connected = false;   // Connection status flag
  bool coverOpen = false;   // True if the printer cover/door is open
  bool paperOut = false;    // True if paper roll is exhausted
  bool overheat = false;    // Thermal protection status flag
  bool lowBattery = false;  // Low battery indicator flag
  bool bufferFull = false;  // True if print buffer is full
  uint8_t battery = 0;      // Battery percentage (0-100%)
  uint8_t lastCmd = 0;      // Last executed command code
};

// Callback type definition for asynchronous status updates
using StatusCallback = std::function<void(const X5hStatus&)>;

class X5hPrinter {
public:
  // Constructor
  X5hPrinter();

  // Connection management
  bool begin(const char* namePrefix = nullptr);                                         // Initialize connection matching device name prefix
  bool begin(NimBLEAddress address);                                                    // Initialize connection using target MAC address
  bool autoConnect(const char* targetName = nullptr, const char* targetMac = nullptr);  // Scan and connect automatically
  void end();                                                                           // Disconnect and release BLE resources
  bool isConnected();                                                                   // Check if currently connected to the printer

  // Print configuration settings
  void setEnergy(uint16_t value);   // Set thermal heating energy level
  void setQuality(uint8_t value);   // Set print quality profile
  void setDelay(uint16_t ms);       // Set line delay duration in milliseconds
  void setPrintMode(uint8_t mode);  // Set printer operational mode

  // Printing operations
  void printText(const char* text, uint8_t scale = 2, bool center = false);     // Print text string (C-str)
  void printText(const String& text, uint8_t scale = 2, bool center = false);   // Print text string (Arduino String)
  void printBitmap(const uint8_t* data, uint16_t widthBytes, uint16_t height);  // Print bitmap from raw byte buffer
  void printImage(const uint8_t* data, uint16_t widthPx, uint16_t height);      // Print image data using pixel width
  void feed(uint16_t pixels);                                                   // Advance paper forward by pixel count
  void retract(uint16_t pixels);                                                // Retract paper backward by pixel count
  void clear();                                                                 // Clear printer internal buffer
  void printSample();                                                           // Print a test pattern page

  // Status and Telemetry
  void enableNotifications(bool enable = true);  // Enable or disable BLE status notifications
  void requestStatus();                          // Query device operational status
  void requestBattery();                         // Query current battery percentage
  X5hStatus getStatus() const {                  // Get current cached status
    return status;
  }
  void onStatus(StatusCallback cb);  // Register status notification callback handler

  // Low-level BLE communications
  bool writeData(const uint8_t* data, size_t length);                              // Send raw data array over BLE
  void sendPacket(uint8_t cmd, const uint8_t* payload = nullptr, size_t len = 0);  // Send structured protocol packet
  void sendPacket(uint8_t cmd, uint8_t b1);                                        // Send packet with 8-bit parameter
  void sendPacket(uint8_t cmd, uint16_t value);                                    // Send packet with 16-bit parameter

private:
  // NimBLE client pointers
  NimBLEClient* pClient = nullptr;
  NimBLERemoteService* pService = nullptr;
  NimBLERemoteCharacteristic* pWriteChar = nullptr;
  NimBLERemoteCharacteristic* pNotifyChar = nullptr;

  // Internal connection states
  bool connected = false;
  bool bleInitialized = false;
  String targetName;

  // Default print parameters
  uint16_t energy = 20000;
  uint8_t quality = 0x35;
  uint16_t lineDelay = 25;
  uint8_t printMode = 0x01;

  // Cached status and callback handle
  X5hStatus status;
  StatusCallback statusCb = nullptr;

  // Internal BLE helper methods
  void initBLE();                                                                     // Initialize NimBLE stack
  NimBLEAdvertisedDevice* findPrinter();                                              // Scan environment for target printer
  bool connectToDevice(NimBLEAdvertisedDevice* device);                               // Establish BLE connection to device
  bool connectToAddress(const NimBLEAddress& address);                                // Connect directly using MAC address
  NimBLERemoteCharacteristic* findWriteCharacteristic(NimBLERemoteService* service);  // Locate writable characteristic
  void setupNotifications();                                                          // Subscribe to device status alerts

  // Internal event handlers and utilities
  static void notifyCallback(NimBLERemoteCharacteristic* pChar, uint8_t* pData, size_t length, bool isNotify);  // BLE notification router
  void handleNotification(uint8_t* data, size_t len);                                                           // Process incoming notification packet

  uint8_t crc8(const uint8_t* data, size_t len);  // Calculate CRC8 frame checksum

  void drawTextToCanvas(uint8_t* canvas, int heightRows, const char* text, int startX, int startY, int scale);  // Render text to bitmap canvas
};

#endif