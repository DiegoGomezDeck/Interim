#import "PlacedInPage.h"

#import <UIKit/UIKit.h>

#include <memory>

@class AltoScreenView;
@class RoomScreensView;

class RoomView;

@protocol RoomScreensViewDelegate <NSObject>

- (void)roomScreensDidChangeFocus:(RoomScreensView*)roomScreens;

@end

@interface RoomScreensView : UIView <PlacedInPage>

@property(nonatomic, weak) id<RoomScreensViewDelegate> delegate;

@property(nonatomic, readonly) NSArray<UILabel*>* captionLabels;

- (instancetype)initWithScreenViews:(NSArray<AltoScreenView*>*)screenViews labels:(NSArray<NSString*>*)labels view:(std::shared_ptr<RoomView>)view NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)roomTapped:(UITapGestureRecognizer*)tap;

- (void)tapAt:(CGPoint)point;

- (void)focusMachine:(NSInteger)machine;

- (void)showOverview;

@end
