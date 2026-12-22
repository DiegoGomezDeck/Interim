#import <UIKit/UIKit.h>

#include <memory>

class AltoKeyListener;

@interface AltoKeyboardView : UIView

- (instancetype)initWithListener:(std::shared_ptr<AltoKeyListener>)listener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)touch:(id)touch beganAt:(CGPoint)point;

- (void)touchEnded:(id)touch;

@end
