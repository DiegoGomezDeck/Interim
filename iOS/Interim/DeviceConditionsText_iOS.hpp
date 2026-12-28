#ifndef DeviceConditionsText_iOS_hpp
#define DeviceConditionsText_iOS_hpp

#import <Foundation/Foundation.h>

#include <string>


class DeviceConditionsText_iOS {
private:
  static std::string nameOf(NSProcessInfoThermalState thermalState);

public:
  static std::string of(NSProcessInfoThermalState thermalState, bool lowPowerMode);

};


#endif
