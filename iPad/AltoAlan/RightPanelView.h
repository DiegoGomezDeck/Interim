#import <UIKit/UIKit.h>

@class InfoView;

@interface RightPanelView : UIView

@property(nonatomic, readonly) UIButton* runsButton;

- (instancetype)initWithInfoView:(InfoView*)infoView NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
