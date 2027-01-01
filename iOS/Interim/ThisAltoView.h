#import <UIKit/UIKit.h>

@class DrivesView;
@class InfoView;

@interface ThisAltoView : UIView

@property(nonatomic) InfoView*             infoView;
@property(nonatomic, readonly) DrivesView* drivesView;

- (instancetype)initWithInfo:(InfoView*)infoView drives:(DrivesView*)drivesView NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
