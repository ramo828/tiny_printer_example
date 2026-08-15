#include <NimBLEDevice.h>
#include "tiny_print.h"

X5hPrinter printer;

// Callback function triggered upon receiving status notifications
void onPrinterStatus(const X5hStatus& st) {
  // Convert 0-15 scale to 0%-100% range
  int batteryPct = map(st.battery, 0, 15, 0, 100);
  batteryPct = constrain(batteryPct, 0, 100);

  Serial.println();
  Serial.println("========== PRINTER STATUS ==========");
  Serial.printf("Battery Level  : %d%% (Level: %d/15)\n", batteryPct, st.battery);
  Serial.printf("Cover          : %s\n", st.coverOpen ? "OPEN !" : "Closed");
  Serial.printf("Paper          : %s\n", st.paperOut ? "OUT !" : "Loaded");
  Serial.printf("Overheat       : %s\n", st.overheat ? "YES !" : "No");
  Serial.printf("Buffer Full    : %s\n", st.bufferFull ? "YES" : "No");
  Serial.printf("Last Command   : 0x%02X\n", st.lastCmd);
  Serial.println("====================================");
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("=== X5H PRINTER - BATTERY & DARK PRINT TEST ===");

  // Define callback before connection is established
  printer.onStatus(onPrinterStatus);

  NimBLEAddress addr("00:00:00:05:95:40", BLE_ADDR_PUBLIC);

  if (!printer.begin(addr)) {
    Serial.println("[ERROR] Connection failed! Device is off or out of range.");
    return;  // Do not proceed if connection fails
  }

  Serial.println("[OK] Connected!");
  delay(500);

  // ============================================================
  // DARK PRINTING & ENERGY SETTINGS
  // ============================================================
  // 1. Heating Energy (0x0000 - 0xFFFF): Higher values heat the thermal head more.
  printer.setEnergy(0xFFFF);

  // 2. Print Quality / Density (0x33): Provides maximum inter-pixel saturation.
  printer.setQuality(0x33);

  // 3. Print Mode: 0x00 is standard print mode.
  printer.setPrintMode(0x00);

  // 4. Inter-line Delay (ms): Optimal delay for proper paper heating
  //    and preventing sudden battery voltage drops.
  printer.setDelay(12);
  // ============================================================

  // 1. Request Status
  Serial.println("[REQUEST] Querying status...");
  printer.requestStatus();
  delay(1000);

  // 2. Request Battery
  Serial.println("[REQUEST] Querying battery...");
  printer.requestBattery();
  delay(2000);

  // 3. Dark Test Print
  Serial.println("[PRINT] Starting dark test print...");
  printer.printText("BUYUK BASKI TESTI", 3, false);
  printer.printText("KOYU BASKI TESTI", 2, true);
  printer.printText("X5H Thermal Printer OK", 1, true);
  printer.printText("Created by Ramiz Mammadli", 1, true);

  printer.feed(80);  // Feed paper

  Serial.println("Test completed.");
}

void loop() {
  delay(10);
}