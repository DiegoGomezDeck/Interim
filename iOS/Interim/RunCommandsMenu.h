#import <UIKit/UIKit.h>

#include <vector>

class RunCommand;

@interface RunCommandsMenu : NSObject

+ (UIMenu*)menuOf:(const std::vector<RunCommand>&)commands choose:(void (^)(NSInteger index))choose;

@end
