#import <UIKit/UIKit.h>

#include "room/DrawnDevice.hpp"

#include <vector>

@interface DrawnDevicesView : UIView

@property(nonatomic, readonly) NSArray<NSString*>* deviceNames;

- (void)showDevices:(const std::vector<DrawnDevice>&)devices;

@end
