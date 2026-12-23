#import <UIKit/UIKit.h>

@class HelpView;
@class InfoView;
@class PrintTrayView;

@interface RightPanelView : UIView

@property(nonatomic, readonly) UIButton* lobbyButton;
@property(nonatomic, readonly) UIButton* saveButton;
@property(nonatomic, readonly) UIButton* overviewButton;
@property(nonatomic, readonly) UIButton* infoTitle;
@property(nonatomic, readonly) UIButton* helpTitle;

- (instancetype)initWithInfoView:(InfoView*)infoView printTrayView:(PrintTrayView*)printTrayView NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithInfoView:(InfoView*)infoView;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)offerOverview;

- (void)showHelpView:(HelpView*)helpView;

- (void)foldOrUnfoldInfo;

- (void)foldOrUnfoldHelp;

- (void)showPrintTrayView:(PrintTrayView*)printTrayView;

@end
