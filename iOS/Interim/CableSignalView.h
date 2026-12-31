#import <UIKit/UIKit.h>

#include "panels/PageRect.hpp"

#include <vector>

class CableLight;

@interface CableSignalView : UIView

@property(nonatomic, readonly) BOOL     lit;
@property(nonatomic, readonly) UIColor* color;

- (void)placeLine:(const std::vector<PageRect>&)line;

- (void)showLight:(const CableLight&)light;

@end
