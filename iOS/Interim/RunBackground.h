#import <UIKit/UIKit.h>

class Run;

@interface RunBackground : NSObject

+ (UIColor*)colorOf:(const Run&)run;

+ (UIBackgroundConfiguration*)rowConfigurationOf:(const Run&)run;

+ (UIUserInterfaceStyle)rowStyleOf:(const Run&)run;

@end
