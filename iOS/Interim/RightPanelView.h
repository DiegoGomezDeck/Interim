#import <UIKit/UIKit.h>

@class HelpView;
@class PanelPartView;
@class SetupView;
@class TileButton;

@interface RightPanelView : UIView

@property(nonatomic, readonly) UIButton*       closeButton;
@property(nonatomic, readonly) UIButton*       roundButton;
@property(nonatomic, readonly) UILabel*        nameLabel;
@property(nonatomic, readonly) TileButton*     lobbyButton;
@property(nonatomic, readonly) TileButton*     overviewButton;
@property(nonatomic, readonly) TileButton*     pauseButton;
@property(nonatomic, readonly) TileButton*     snapshotButton;
@property(nonatomic, readonly) TileButton*     setupButton;
@property(nonatomic, readonly) TileButton*     storyButton;
@property(nonatomic, readonly) TileButton*     keyboardButton;
@property(nonatomic, readonly) TileButton*     keysetButton;
@property(nonatomic, readonly) PanelPartView*  descriptionPart;
@property(nonatomic, readonly) PanelPartView*  helpPart;
@property(nonatomic, readonly) PanelPartView*  usingInterimPart;
@property(nonatomic, readonly) SetupView*      setupView;
@property(nonatomic) BOOL                      showsSetup;

- (instancetype)init NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)placeTheRoundButtonAt:(CGRect)frame shown:(BOOL)shown;

- (void)placeNoRoundButton;

- (void)foldDescription;

- (void)offerOverview;

- (void)offerStory;

- (void)showPaused:(BOOL)paused;

- (void)showDescriptionView:(HelpView*)descriptionView helpView:(HelpView*)helpView usingInterimView:(HelpView*)usingInterimView;

- (void)showUsingInterimOn:(NSString*)section;

@end
