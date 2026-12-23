#import "RunCommandsMenu.h"

#include "RunCommand.hpp"

@implementation RunCommandsMenu

+ (UIMenu*)menuOf:(const std::vector<RunCommand>&)commands choose:(void (^)(NSInteger index))choose {
  NSMutableArray<UIAction*>* actions = [NSMutableArray array];
  for (size_t index = 0; index < commands.size(); index++) {
    UIAction* action = [UIAction actionWithTitle:[NSString stringWithUTF8String:commands[index].label().c_str()] image:nil identifier:nil handler:^(UIAction* chosen) {
      choose((NSInteger) index);
    }];
    action.subtitle = [NSString stringWithUTF8String:commands[index].text().c_str()];
    [actions addObject:action];
  }
  return [UIMenu menuWithChildren:actions];
}

@end
