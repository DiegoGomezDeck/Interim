#import <UIKit/UIKit.h>

#include "room/HelpPlace.hpp"

#include <vector>

@class PrintTrayView;

@interface HelpPlacesView : UIView

@property(nonatomic, readonly) NSArray<UIButton*>* buttons;
@property(nonatomic, copy) void (^helpListener)(NSString* section);
@property(nonatomic, copy) PrintTrayView* (^trayProvider)(int machine);

- (void)placeHelp:(const std::vector<HelpPlace>&)places;

- (void)touchPrinterOf:(int)machine from:(UIView*)touched;

@end
