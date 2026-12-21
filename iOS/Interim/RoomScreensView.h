#import <UIKit/UIKit.h>

@class AltoScreenView;
@class RoomScreensView;

class RoomView;

@protocol RoomScreensViewDelegate <NSObject>

- (void)roomScreensDidChangeFocus:(RoomScreensView*)roomScreens;

@end

@interface RoomScreensView : UIView

@property(nonatomic, weak) id<RoomScreensViewDelegate> delegate;

- (instancetype)initWithScreenViews:(NSArray<AltoScreenView*>*)screenViews view:(RoomView*)view NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)roomTapped:(UITapGestureRecognizer*)tap;

- (void)tapAt:(CGPoint)point;

- (void)showOverview;

- (CGRect)frameInPage:(CGRect)page free:(CGRect)free;

@end
