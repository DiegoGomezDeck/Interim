#import "MonitorMenu.h"

#include "panels/MonitorChoice.hpp"

@implementation MonitorMenu

+ (UIMenu*)menuWithChosen:(const MonitorChoice&)chosen choose:(void (^)(const MonitorChoice& choice))choose {
  NSMutableArray<UIAction*>* actions = [NSMutableArray array];
  for (const MonitorChoice& each : MonitorChoice::all()) {
    const MonitorChoice choice = each;
    UIAction*           action = [UIAction actionWithTitle:@(choice.name().c_str()) image:nil identifier:nil handler:^(UIAction* tapped) {
      choose(choice);
    }];
    action.subtitle = @(choice.detail().c_str());
    action.state    = choice == chosen ? UIMenuElementStateOn : UIMenuElementStateOff;
    [actions addObject:action];
  }
  return [UIMenu menuWithChildren:actions];
}

@end
