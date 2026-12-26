#import <UIKit/UIKit.h>

@class HelpView;
@class InfoView;
@class LookChoiceButton;

@interface RightPanelView : UIView

@property(nonatomic, readonly) UIButton*         closeButton;
@property(nonatomic, readonly) UIButton*         lobbyButton;
@property(nonatomic, readonly) UIButton*         saveButton;
@property(nonatomic, readonly) UIButton*         overviewButton;
@property(nonatomic, readonly) UIButton*         storyButton;
@property(nonatomic, readonly) UIButton*         titleBarsButton;
@property(nonatomic, readonly) LookChoiceButton* backgroundButton;
@property(nonatomic, readonly) LookChoiceButton* borderButton;
@property(nonatomic, readonly) UIButton*         infoTitle;
@property(nonatomic, readonly) UIButton*         helpTitle;
@property(nonatomic, readonly) UIButton*         usingInterimTitle;

- (instancetype)initWithInfoView:(InfoView*)infoView NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)offerOverview;

- (void)offerStory;

- (void)showHelpView:(HelpView*)helpView usingInterimView:(HelpView*)usingInterimView;

- (void)foldOrUnfoldInfo;

- (void)foldOrUnfoldHelp;

- (void)foldOrUnfoldUsingInterim;

@end
