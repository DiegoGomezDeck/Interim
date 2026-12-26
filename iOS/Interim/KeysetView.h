#import <UIKit/UIKit.h>

#include <memory>

class KeysetListener;

@interface KeysetView : UIView

@property(nonatomic, readonly) UIButton* closeButton;

- (instancetype)initWithListener:(std::shared_ptr<KeysetListener>)listener NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)touch:(id)touch beganAt:(CGPoint)point;

- (void)touchEnded:(id)touch;

@end
