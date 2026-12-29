#import <UIKit/UIKit.h>

#include "room/DrawnBox.hpp"

#include <vector>

@interface AltoDrawingView : UIView

@property(nonatomic, readonly) NSUInteger boxCount;

+ (void)drawBoxes:(const std::vector<DrawnBox>&)boxes;

- (void)showBoxes:(const std::vector<DrawnBox>&)boxes;

@end
