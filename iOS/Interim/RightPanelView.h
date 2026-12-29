#import <UIKit/UIKit.h>

@class AppearanceView;
@class HelpView;
@class InfoView;
@class PanelPartView;
@class TileButton;

@interface RightPanelView : UIView

@property(nonatomic, readonly) UIButton*       closeButton;
@property(nonatomic, readonly) UIButton*       roundButton;
@property(nonatomic, readonly) UILabel*        nameLabel;
@property(nonatomic, readonly) TileButton*     lobbyButton;
@property(nonatomic, readonly) TileButton*     overviewButton;
@property(nonatomic, readonly) TileButton*     pauseButton;
@property(nonatomic, readonly) TileButton*     snapshotButton;
@property(nonatomic, readonly) TileButton*     storyButton;
@property(nonatomic, readonly) TileButton*     keyboardButton;
@property(nonatomic, readonly) TileButton*     keysetButton;
@property(nonatomic, readonly) TileButton*     monitorButton;
@property(nonatomic, readonly) PanelPartView*  infoPart;
@property(nonatomic, readonly) PanelPartView*  helpPart;
@property(nonatomic, readonly) PanelPartView*  usingInterimPart;
@property(nonatomic, readonly) PanelPartView*  appearancePart;
@property(nonatomic, readonly) AppearanceView* appearanceView;

- (instancetype)initWithInfoView:(InfoView*)infoView NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)placeTheRoundButtonAt:(CGRect)frame shown:(BOOL)shown;

- (void)placeNoRoundButton;

- (void)foldInfo;

- (void)offerOverview;

- (void)offerStory;

- (void)offerMonitor:(BOOL)offered;

- (void)showPaused:(BOOL)paused;

- (void)showHelpView:(HelpView*)helpView usingInterimView:(HelpView*)usingInterimView;

@end
