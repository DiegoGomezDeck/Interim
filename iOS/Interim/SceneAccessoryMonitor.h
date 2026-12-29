#import "MonitorSource.h"

#import <UIKit/UIKit.h>

@class MonitorViewController;

@interface SceneAccessoryMonitor : NSObject <MonitorSource>

- (instancetype)initWithController:(UIViewController*)controller monitor:(MonitorViewController*)monitor NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

@end
