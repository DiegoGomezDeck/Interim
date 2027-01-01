#import <UIKit/UIKit.h>

@interface VeiledRoomView : UIView

@property(nonatomic, readonly) UILabel* noticeLabel;

- (instancetype)initWithNotice:(NSString*)notice NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)placeIn:(CGRect)page free:(CGRect)free;

@end
