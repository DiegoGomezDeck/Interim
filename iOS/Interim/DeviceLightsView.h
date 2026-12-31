#import <UIKit/UIKit.h>

#include "room/AltoLights.hpp"
#include "room/DeviceLight.hpp"

#include <vector>

@interface DeviceLightsView : UIView

@property(nonatomic) BOOL                         paused;
@property(nonatomic, readonly) NSUInteger         lampCount;
@property(nonatomic, readonly) NSArray<UIColor*>* litColors;
@property(nonatomic, readonly) NSUInteger         soundingCount;

- (void)placeLights:(const std::vector<DeviceLight>&)lights;

- (void)showWork:(const AltoLights&)work;

@end
