#include "tiny_print.h"
#include <vector>
#include <cstring>

// ============================================================
// BLE Service and Characteristic UUID Constants
// ============================================================
static const char* X5H_SERVICE_AE30 = "0000ae30-0000-1000-8000-00805f9b34fb";  // Main printer service
static const char* X5H_CHAR_AE01 = "0000ae01-0000-1000-8000-00805f9b34fb";     // Primary write characteristic (No Response)
static const char* X5H_CHAR_AE02 = "0000ae02-0000-1000-8000-00805f9b34fb";     // Status notification characteristic
static const char* X5H_CHAR_AE03 = "0000ae03-0000-1000-8000-00805f9b34fb";     // Secondary write characteristic (No Response)
static const char* X5H_CHAR_AE10 = "0000ae10-0000-1000-8000-00805f9b34fb";     // Alternative write characteristic (With Response)
static const char* X5H_NAME = "X5h-0000";                                      // Default advertised BLE device name

// Global instance pointer used for static BLE notification callbacks
static X5hPrinter* g_instance = nullptr;

// ============================================================
// Constructor
// ============================================================
X5hPrinter::X5hPrinter() {
  g_instance = this;      // Assign current instance for global callback lookup
  targetName = X5H_NAME;  // Set default target device name
}

// ============================================================
// CRC8 Calculation (Polynomial 0x07)
// ============================================================
uint8_t X5hPrinter::crc8(const uint8_t* data, size_t len) {
  uint8_t crc = 0x00;
  if (!data) return 0;
  for (size_t i = 0; i < len; i++) {
    crc ^= data[i];
    for (uint8_t j = 0; j < 8; j++) {
      if (crc & 0x80) crc = ((crc << 1) ^ 0x07) & 0xFF;
      else crc = (crc << 1) & 0xFF;
    }
  }
  return crc;
}

// ============================================================
// Protocol Frame Assembly & Packet Transmission
// Packet Structure: [0x51, 0x78, CMD, 0x00, LEN_L, LEN_H, PAYLOAD..., CRC8, 0xFF]
// ============================================================
void X5hPrinter::sendPacket(uint8_t cmd, const uint8_t* payload, size_t len) {
  if (!isConnected()) return;
  if (len > 240) return;  // Prevent buffer overflow

  uint8_t packet[256];
  packet[0] = 0x51;               // Protocol magic byte 1
  packet[1] = 0x78;               // Protocol magic byte 2
  packet[2] = cmd;                // Command byte
  packet[3] = 0x00;               // Reserved flag
  packet[4] = len & 0xFF;         // Payload length low byte
  packet[5] = (len >> 8) & 0xFF;  // Payload length high byte

  if (payload && len) memcpy(&packet[6], payload, len);

  packet[6 + len] = crc8(payload, len);  // Append checksum
  packet[7 + len] = 0xFF;                // Packet footer byte

  writeData(packet, 8 + len);
  delay(lineDelay);  // Inter-packet processing delay
}

void X5hPrinter::sendPacket(uint8_t cmd, uint8_t b1) {
  uint8_t p[1] = { b1 };
  sendPacket(cmd, p, 1);
}

void X5hPrinter::sendPacket(uint8_t cmd, uint16_t value) {
  uint8_t p[2] = { (uint8_t)(value & 0xFF), (uint8_t)(value >> 8) };
  sendPacket(cmd, p, 2);
}

// ============================================================
// Low-level BLE Write Operation
// ============================================================
bool X5hPrinter::writeData(const uint8_t* data, size_t length) {
  if (!connected || !pClient || !pClient->isConnected() || !pWriteChar) {
    connected = false;
    return false;
  }
  if (!data || length == 0) return false;

  bool result = pWriteChar->writeValue(data, length, false);

  if (!result) {
    Serial.println("[PRINT] Write failed!");
  }
  return result;
}

// ============================================================
// Font Rendering & Text Canvas Rasterization
// ============================================================
void X5hPrinter::drawTextToCanvas(uint8_t* canvas, int heightRows, const char* text, int startX, int startY, int scale) {
  int currentX = startX;
  const uint8_t* p = (const uint8_t*)text;

  while (*p) {
    uint8_t glyph[8];
    uint16_t code = 0;
    int bytes = 1;

    if ((*p & 0x80) == 0) {
      code = *p;
      x5hGetFontGlyph((char)code, glyph);
    } else if ((*p & 0xE0) == 0xC0 && p[1]) {
      code = ((*p & 0x1F) << 6) | (p[1] & 0x3F);
      x5hGetFontGlyphAz(code, glyph);
      bytes = 2;
    } else {
      p++;
      continue;
    }

    for (int row = 0; row < 8; row++) {
      uint8_t fontByte = glyph[row];
      for (int col = 0; col < 8; col++) {
        if (fontByte & (0x80 >> col)) {
          for (int sy = 0; sy < scale; sy++) {
            for (int sx = 0; sx < scale; sx++) {
              int px = currentX + col * scale + sx;
              int py = startY + row * scale + sy;
              if (px >= 0 && px < 384 && py >= 0 && py < heightRows) {
                int byteIdx = py * X5H_PRINTER_WIDTH_BYTES + (px / 8);
                canvas[byteIdx] |= (1 << (px % 8));
              }
            }
          }
        }
      }
    }
    currentX += 8 * scale;
    p += bytes;
  }
}

// ============================================================
// High-Level Text Printing Method
// ============================================================
void X5hPrinter::printText(const char* text, uint8_t scale, bool center) {
  if (!text || !isConnected()) return;

  Serial.printf("[PRINT] Text: %s\n", text);

  sendPacket(0xA4, quality);
  delay(30);
  sendPacket(0xAF, energy);
  delay(40);
  sendPacket(0xBE, printMode);
  delay(40);

  int h = 8 * scale + 16;
  if (h > 120) h = 120;

  uint8_t* canvas = (uint8_t*)calloc(h * X5H_PRINTER_WIDTH_BYTES, 1);
  if (!canvas) return;

  int startX = center ? 20 : 8;
  drawTextToCanvas(canvas, h, text, startX, 4, scale);

  for (int r = 0; r < h; r++) {
    sendPacket(0xA2, &canvas[r * X5H_PRINTER_WIDTH_BYTES], X5H_PRINTER_WIDTH_BYTES);
  }

  free(canvas);
  delay(150);
}

void X5hPrinter::printText(const String& text, uint8_t scale, bool center) {
  printText(text.c_str(), scale, center);
}

// ============================================================
// Bitmap & Raw Image Printing
// ============================================================
void X5hPrinter::printBitmap(const uint8_t* data, uint16_t widthBytes, uint16_t height) {
  if (!data || !isConnected() || widthBytes == 0 || height == 0) return;

  Serial.printf("[PRINT] Bitmap %u x %u\n", widthBytes * 8, height);

  sendPacket(0xA4, quality);
  delay(20);
  sendPacket(0xAF, energy);
  delay(30);
  sendPacket(0xBE, (uint8_t)0x00);
  delay(30);

  for (uint16_t r = 0; r < height; r++) {
    if (widthBytes == X5H_PRINTER_WIDTH_BYTES) {
      sendPacket(0xA2, &data[r * widthBytes], X5H_PRINTER_WIDTH_BYTES);
    } else {
      uint8_t row[X5H_PRINTER_WIDTH_BYTES] = { 0 };
      size_t copy = (widthBytes < X5H_PRINTER_WIDTH_BYTES) ? widthBytes : X5H_PRINTER_WIDTH_BYTES;
      memcpy(row, &data[r * widthBytes], copy);
      sendPacket(0xA2, row, X5H_PRINTER_WIDTH_BYTES);
    }
  }
  delay(100);
}

void X5hPrinter::printImage(const uint8_t* data, uint16_t widthPx, uint16_t height) {
  uint16_t wBytes = (widthPx + 7) / 8;
  printBitmap(data, wBytes, height);
}

// ============================================================
// Paper Movement Commands
// ============================================================
void X5hPrinter::feed(uint16_t pixels) {
  if (!isConnected()) return;
  sendPacket(0xA1, pixels);
}

void X5hPrinter::retract(uint16_t pixels) {
  if (!isConnected()) return;
  sendPacket(0xA0, pixels);
}

void X5hPrinter::clear() {
  feed(50);
}

// ============================================================
// Print Configuration Setters
// ============================================================
void X5hPrinter::setEnergy(uint16_t v) {
  energy = v;
}
void X5hPrinter::setQuality(uint8_t v) {
  quality = v;
}
void X5hPrinter::setDelay(uint16_t ms) {
  lineDelay = ms;
}
void X5hPrinter::setPrintMode(uint8_t m) {
  printMode = m;
}

// ============================================================
// Static Notification Handler Bridge
// ============================================================
void X5hPrinter::notifyCallback(NimBLERemoteCharacteristic* pChar, uint8_t* pData, size_t length, bool isNotify) {
  if (g_instance) {
    g_instance->handleNotification(pData, length);
  }
}

// ============================================================
// Notification Payload Processing & Dispatching
// ============================================================
void X5hPrinter::handleNotification(uint8_t* data, size_t len) {
  if (len < 8) return;
  if (data[0] != 0x51 || data[1] != 0x78) return;  // Verify magic header

  uint8_t cmd = data[2];
  uint16_t plen = data[4] | (data[5] << 8);

  Serial.printf("[BLE NOTIFY] CMD: 0x%02X, PLEN: %d\n", cmd, plen);

  if (cmd == 0xA3) {
    // Printer Status & Battery Level Response
    uint8_t statusByte = data[5];
    status.coverOpen = (statusByte & 0x01) != 0;  // Bit 0: Cover Sensor
    status.paperOut = (statusByte & 0x02) != 0;   // Bit 1: Paper Sensor
    status.overheat = (statusByte & 0x04) != 0;   // Bit 2: Overheat Sensor
    status.bufferFull = false;
    status.battery = data[7];  // Raw 0-15 level (0x0F = 15)
    status.lastCmd = cmd;

    if (statusCb) statusCb(status);
  } else if (cmd == 0xAE) {
    // Buffer Status Response
    status.bufferFull = (data[5] == 0x10 || data[6] == 0x10);
    status.lastCmd = cmd;

    if (statusCb) statusCb(status);
  } else if (cmd == 0xBA) {
    // Battery ADC Response
    uint16_t rawAdc = 0;
    if (plen >= 2 && len >= 8) {
      rawAdc = data[5] | (data[6] << 8);
    } else if (len >= 6) {
      rawAdc = data[5];
    }

    Serial.printf("[BLE] Battery Raw ADC: %u\n", rawAdc);

    // Map ADC range (3400..4095) to 0..15 level
    if (rawAdc >= 4095) {
      status.battery = 15;
    } else if (rawAdc <= 3400) {
      status.battery = 0;
    } else {
      status.battery = (uint8_t)(((rawAdc - 3400) * 15) / (4095 - 3400));
    }

    status.lastCmd = cmd;
    if (statusCb) statusCb(status);
  }
}

// ============================================================
// BLE Notification Subscription Management
// ============================================================
void X5hPrinter::enableNotifications(bool enable) {
  if (!pNotifyChar) {
    Serial.println("[BLE ERROR] Notify characteristic not found!");
    return;
  }

  if (enable) {
    bool success = pNotifyChar->subscribe(true, notifyCallback);
    if (success) {
      Serial.println("[BLE] Notifications (AE02) enabled.");
    } else {
      Serial.println("[BLE ERROR] Failed to enable notifications!");
    }
  } else {
    pNotifyChar->unsubscribe();
    Serial.println("[BLE] Notifications disabled.");
  }
}

void X5hPrinter::requestStatus() {
  sendPacket(0xA3, (uint8_t)0x00);
}

void X5hPrinter::requestBattery() {
  // X5H battery query packet frame: 51 78 BA 00 00 00 00 FF
  uint8_t pkt[] = { 0x51, 0x78, 0xBA, 0x00, 0x00, 0x00, 0x00, 0xFF };

  if (pWriteChar) {
    pWriteChar->writeValue(pkt, sizeof(pkt), false);
  }
}

void X5hPrinter::onStatus(StatusCallback cb) {
  statusCb = cb;
}

// ============================================================
// BLE Stack Initialization & Connection Management
// ============================================================
void X5hPrinter::initBLE() {
  if (bleInitialized) return;
  Serial.println("[BLE] Initializing NimBLE...");
  NimBLEDevice::init("");
  NimBLEDevice::setPower(ESP_PWR_LVL_P9);
  bleInitialized = true;
  Serial.println("[BLE] NimBLE ready.");
}

bool X5hPrinter::isConnected() {
  if (!connected || !pClient || !pClient->isConnected() || !pWriteChar) {
    connected = false;
    return false;
  }
  return true;
}

void X5hPrinter::end() {
  enableNotifications(false);
  connected = false;
  pWriteChar = nullptr;
  pNotifyChar = nullptr;
  pService = nullptr;
  if (pClient) {
    if (pClient->isConnected()) {
      pClient->disconnect();
      delay(200);
    }
    NimBLEDevice::deleteClient(pClient);
    pClient = nullptr;
  }
  Serial.println("[BLE] Printer disconnected and cleaned up.");
}

// Resolves write characteristic priority (AE01 > AE03 > AE10)
NimBLERemoteCharacteristic* X5hPrinter::findWriteCharacteristic(NimBLERemoteService* service) {
  if (!service) return nullptr;

  NimBLERemoteCharacteristic* ch = service->getCharacteristic(NimBLEUUID(X5H_CHAR_AE01));
  if (ch && (ch->canWriteNoResponse() || ch->canWrite())) {
    Serial.println("[BLE] Found write characteristic: AE01");
    return ch;
  }

  ch = service->getCharacteristic(NimBLEUUID(X5H_CHAR_AE03));
  if (ch && (ch->canWriteNoResponse() || ch->canWrite())) {
    Serial.println("[BLE] Found write characteristic: AE03");
    return ch;
  }

  ch = service->getCharacteristic(NimBLEUUID(X5H_CHAR_AE10));
  if (ch && ch->canWrite()) {
    Serial.println("[BLE] Found write characteristic: AE10");
    return ch;
  }

  return nullptr;
}

bool X5hPrinter::connectToDevice(NimBLEAdvertisedDevice* device) {
  if (!device) return false;

  NimBLEAddress address = device->getAddress();
  Serial.printf("[BLE] Address: %s\n", address.toString().c_str());

  if (pClient) {
    if (pClient->isConnected()) pClient->disconnect();
    NimBLEDevice::deleteClient(pClient);
    pClient = nullptr;
  }

  pService = nullptr;
  pWriteChar = nullptr;
  pNotifyChar = nullptr;
  connected = false;

  pClient = NimBLEDevice::createClient();
  if (!pClient) return false;

  pClient->setConnectionParams(12, 24, 0, 100);
  pClient->setConnectTimeout(10 * 1000);

  Serial.println("[BLE] Connecting to printer...");
  if (!pClient->connect(address)) {
    Serial.println("[BLE] Connection failed!");
    NimBLEDevice::deleteClient(pClient);
    pClient = nullptr;
    return false;
  }

  Serial.println("[BLE] Connection successful!");
  connected = true;

  // Retrieve AE30 primary service
  pService = pClient->getService(NimBLEUUID(X5H_SERVICE_AE30));
  if (!pService) {
    Serial.println("[BLE] AE30 service not found!");
    end();
    return false;
  }

  Serial.println("[BLE] AE30 service found!");

  // Discover notify and write characteristics
  pNotifyChar = pService->getCharacteristic(NimBLEUUID(X5H_CHAR_AE02));
  pWriteChar = findWriteCharacteristic(pService);

  if (!pWriteChar) {
    Serial.println("[BLE] Write characteristic not found!");
    end();
    return false;
  }

  // Subscribe to AE02 notifications for status and battery updates
  if (pNotifyChar && pNotifyChar->canNotify()) {
    enableNotifications(true);
  }

  Serial.println("[BLE] Printer ready!");
  return true;
}

bool X5hPrinter::connectToAddress(const NimBLEAddress& address) {
  initBLE();

  if (pClient) {
    if (pClient->isConnected()) pClient->disconnect();
    NimBLEDevice::deleteClient(pClient);
    pClient = nullptr;
  }

  pService = nullptr;
  pWriteChar = nullptr;
  pNotifyChar = nullptr;
  connected = false;

  pClient = NimBLEDevice::createClient();
  if (!pClient) return false;

  pClient->setConnectionParams(12, 24, 0, 100);
  pClient->setConnectTimeout(10 * 1000);

  Serial.printf("[BLE] MAC: %s\n", address.toString().c_str());
  if (!pClient->connect(address)) {
    Serial.println("[BLE] Connection failed!");
    NimBLEDevice::deleteClient(pClient);
    pClient = nullptr;
    return false;
  }

  connected = true;
  Serial.println("[BLE] Connection successful!");

  pService = pClient->getService(NimBLEUUID(X5H_SERVICE_AE30));
  if (!pService) {
    Serial.println("[BLE] AE30 service not found!");
    end();
    return false;
  }

  pNotifyChar = pService->getCharacteristic(NimBLEUUID(X5H_CHAR_AE02));
  pWriteChar = findWriteCharacteristic(pService);

  if (!pWriteChar) {
    Serial.println("[BLE] Write characteristic not found!");
    end();
    return false;
  }

  if (pNotifyChar && pNotifyChar->canNotify()) {
    enableNotifications(true);
  }

  Serial.println("[BLE] Printer ready!");
  return true;
}

NimBLEAdvertisedDevice* X5hPrinter::findPrinter() {
  NimBLEScan* scan = NimBLEDevice::getScan();
  if (!scan) return nullptr;

  Serial.println("[BLE] Scanning for X5H printer...");
  scan->clearResults();
  NimBLEScanResults results = scan->getResults(5, false);

  int count = results.getCount();
  Serial.printf("[BLE] Found devices count: %d\n", count);

  for (int i = 0; i < count; i++) {
    const NimBLEAdvertisedDevice* device = results.getDevice(i);
    if (!device) continue;

    String name = device->haveName() ? String(device->getName().c_str()) : "";
    String addr = String(device->getAddress().toString().c_str());

    Serial.printf("[BLE] %s | %s\n", name.c_str(), addr.c_str());

    if (device->haveName() && name.equalsIgnoreCase(targetName)) {
      Serial.println("[BLE] Found printer by name!");
      return const_cast<NimBLEAdvertisedDevice*>(device);
    }

    if (device->isAdvertisingService(NimBLEUUID(X5H_SERVICE_AE30))) {
      Serial.println("[BLE] Found printer by AE30 service!");
      return const_cast<NimBLEAdvertisedDevice*>(device);
    }
  }

  Serial.println("[BLE] X5H printer not found.");
  return nullptr;
}

bool X5hPrinter::begin(const char* namePrefix) {
  initBLE();
  if (namePrefix && strlen(namePrefix) > 0) targetName = namePrefix;
  else targetName = X5H_NAME;

  auto* device = findPrinter();
  if (!device) return false;
  return connectToDevice(device);
}

bool X5hPrinter::begin(NimBLEAddress address) {
  return connectToAddress(address);
}

bool X5hPrinter::autoConnect(const char* targetName_, const char* targetMac) {
  initBLE();

  if (targetMac && strlen(targetMac) > 0) {
    NimBLEAddress address(std::string(targetMac), BLE_ADDR_PUBLIC);
    if (connectToAddress(address)) return true;
  }

  if (targetName_ && strlen(targetName_) > 0) targetName = targetName_;
  else targetName = X5H_NAME;

  auto* device = findPrinter();
  if (!device) return false;
  return connectToDevice(device);
}

void X5hPrinter::printSample() {
  printText("Hello World!", 2, true);
  printText("X5H Printer OK", 2, true);
  feed(80);
}