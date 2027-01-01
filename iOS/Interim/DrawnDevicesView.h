#import <UIKit/UIKit.h>

#include "room/DrawnDevice.hpp"

#include <vector>

@interface DrawnDevicesView : UIView

@property(nonatomic, readonly) NSArray<NSString*>* deviceNames;
@property(nonatomic, readonly) NSArray<NSString*>* packNames;

- (void)showDevices:(const std::vector<DrawnDevice>&)devices;

@end
