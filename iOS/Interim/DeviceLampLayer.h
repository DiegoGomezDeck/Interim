#import <QuartzCore/QuartzCore.h>

#include "room/AltoLights.hpp"
#include "room/DeviceLight.hpp"

@interface DeviceLampLayer : CALayer

@property(nonatomic, readonly) BOOL       lit;
@property(nonatomic, readonly) BOOL       sounding;
@property(nonatomic, readonly) CGColorRef color;

+ (instancetype)layerOf:(const DeviceLight&)light;

- (void)showWork:(const AltoLights&)work;

@end
