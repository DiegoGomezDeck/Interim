#import <UIKit/UIKit.h>

#include <memory>

class MouseButtonListener;

@interface MouseButtonsView : UIView

- (instancetype)initWithListener:(std::shared_ptr<MouseButtonListener>)listener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)touch:(id)touch beganAt:(CGPoint)point;

- (void)touchEnded:(id)touch;

@end
