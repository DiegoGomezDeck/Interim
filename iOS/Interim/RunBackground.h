#import <UIKit/UIKit.h>

#include <string>

class Run;

@interface RunBackground : NSObject

+ (UIColor*)colorOf:(const Run&)run;

+ (BOOL)showsImageOf:(const Run&)run inFolder:(const std::string&)folder;

+ (UIColor*)pageColorOf:(const Run&)run inFolder:(const std::string&)folder;

+ (UIImageView*)imageViewOf:(const Run&)run inFolder:(const std::string&)folder;

+ (UIBackgroundConfiguration*)rowConfigurationOf:(const Run&)run;

+ (UIUserInterfaceStyle)rowStyleOf:(const Run&)run;

@end
