#ifndef DeviceConditions_iOS_hpp
#define DeviceConditions_iOS_hpp

#import <Foundation/Foundation.h>

typedef void (^DeviceConditionsObserver)(NSProcessInfoThermalState thermalState, bool lowPowerMode);


class DeviceConditions_iOS {
private:
  NSNotificationCenter* const _notifications;
  id                          _thermalStateChanges;
  id                          _lowPowerModeChanges;

public:
  explicit DeviceConditions_iOS(DeviceConditionsObserver observer);

  DeviceConditions_iOS(NSProcessInfo* device, NSNotificationCenter* notifications, DeviceConditionsObserver observer);

  DeviceConditions_iOS(const DeviceConditions_iOS&) = delete;

  DeviceConditions_iOS& operator=(const DeviceConditions_iOS&) = delete;

  ~DeviceConditions_iOS();

};


#endif
