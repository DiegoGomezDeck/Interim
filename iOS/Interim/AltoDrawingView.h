#import <UIKit/UIKit.h>

#include "room/DrawnBox.hpp"

#include <vector>

@interface AltoDrawingView : UIView

@property(nonatomic, readonly) NSUInteger boxCount;

- (void)showBoxes:(const std::vector<DrawnBox>&)boxes;

@end
