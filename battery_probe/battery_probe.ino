#include <Wire.h>
#define XPOWERS_CHIP_AXP2101
#include <XPowersLib.h>

XPowersPMU pmu;

void setup() {
  Serial.begin(115200);
  delay(2000);
  Wire.begin(8, 7);
  if (!pmu.begin(Wire, AXP2101_SLAVE_ADDRESS, 8, 7)) {
    Serial.println("AXP2101 not found");
    while (1) delay(1000);
  }
  pmu.enableBattDetection();
  pmu.enableBattVoltageMeasure();
  pmu.enableVbusVoltageMeasure();
}

void loop() {
  Serial.printf("battery=%d  mV=%u  pct=%d  charging=%d  vbus=%d  vbus_mV=%u\n",
                pmu.isBatteryConnect(), pmu.getBattVoltage(), pmu.getBatteryPercent(),
                pmu.isCharging(), pmu.isVbusIn(), pmu.getVbusVoltage());
  delay(1000);
}
