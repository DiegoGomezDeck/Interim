#import <UIKit/UIKit.h>

@class InfoView;
@class PrintTrayView;

@interface RightPanelView : UIView

@property(nonatomic, readonly) UIButton* runsButton;
@property(nonatomic, readonly) UIButton* overviewButton;

- (instancetype)initWithInfoView:(InfoView*)infoView printTrayView:(PrintTrayView*)printTrayView NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithInfoView:(InfoView*)infoView;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)offerOverview;

- (void)showInfoView:(InfoView*)infoView printTrayView:(PrintTrayView*)printTrayView;

@end
