#import "DeviceConditionsText_iOS.hpp"


std::string DeviceConditionsText_iOS::nameOf(NSProcessInfoThermalState thermalState) {
  switch (thermalState) {
    case NSProcessInfoThermalStateNominal:
      return "nominal";
    case NSProcessInfoThermalStateFair:
      return "fair";
    case NSProcessInfoThermalStateSerious:
      return "serious";
    case NSProcessInfoThermalStateCritical:
      return "critical";
  }
  return "unknown";
}

std::string DeviceConditionsText_iOS::of(NSProcessInfoThermalState thermalState, bool lowPowerMode) {
  return "the device's thermal state is " + nameOf(thermalState) + ", Low Power Mode is " + (lowPowerMode ? "on" : "off");
}
