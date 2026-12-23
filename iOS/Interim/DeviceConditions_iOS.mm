#import "DeviceConditions_iOS.hpp"


static void tell(NSProcessInfo* device, DeviceConditionsObserver observer) {
  observer(device.thermalState, device.isLowPowerModeEnabled);
}

static id tellOnEach(NSNotificationName change, NSProcessInfo* device, NSNotificationCenter* notifications, DeviceConditionsObserver observer) {
  return [notifications addObserverForName:change object:nil queue:nil usingBlock:^(NSNotification* notification) {
    tell(device, observer);
  }];
}

DeviceConditions_iOS::DeviceConditions_iOS(DeviceConditionsObserver observer) :
  DeviceConditions_iOS(NSProcessInfo.processInfo, NSNotificationCenter.defaultCenter, observer)
{
}

DeviceConditions_iOS::DeviceConditions_iOS(NSProcessInfo* device, NSNotificationCenter* notifications, DeviceConditionsObserver observer) :
  _notifications(notifications),
  _thermalStateChanges(nil),
  _lowPowerModeChanges(nil)
{
  tell(device, observer);
  _thermalStateChanges = tellOnEach(NSProcessInfoThermalStateDidChangeNotification, device, notifications, observer);
  _lowPowerModeChanges = tellOnEach(NSProcessInfoPowerStateDidChangeNotification, device, notifications, observer);
}

DeviceConditions_iOS::~DeviceConditions_iOS() {
  [_notifications removeObserver:_thermalStateChanges];
  [_notifications removeObserver:_lowPowerModeChanges];
}
