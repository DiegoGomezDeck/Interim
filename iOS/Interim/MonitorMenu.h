#import <UIKit/UIKit.h>

class MonitorChoice;

@interface MonitorMenu : NSObject

+ (UIMenu*)menuWithChosen:(const MonitorChoice&)chosen choose:(void (^)(const MonitorChoice& choice))choose;

@end
