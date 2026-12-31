#import <UIKit/UIKit.h>

#include "room/DeskPart.hpp"

#include <vector>

@interface DeskPartsView : UIView

@property(nonatomic, readonly) NSArray<UIButton*>* buttons;
@property(nonatomic, copy) void (^helpListener)(NSString* section);

- (void)placeParts:(const std::vector<DeskPart>&)parts;

@end
