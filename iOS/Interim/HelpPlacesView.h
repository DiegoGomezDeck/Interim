#import <UIKit/UIKit.h>

#include "room/HelpPlace.hpp"

#include <vector>

@interface HelpPlacesView : UIView

@property(nonatomic, readonly) NSArray<UIButton*>* buttons;
@property(nonatomic, copy) void (^helpListener)(NSString* section);

- (void)placeHelp:(const std::vector<HelpPlace>&)places;

@end
