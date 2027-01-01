#import <UIKit/UIKit.h>

#include "SetupValues.hpp"

@class AppearanceView;
@class SetupView;

class RoomSetup;
class SetupText;

@protocol SetupViewDelegate <NSObject>

- (void)setupViewDidChange:(SetupView*)setupView;

- (void)setupViewDidAskToGo:(SetupView*)setupView;

- (void)setupViewDidAskToGoBack:(SetupView*)setupView;

@end

@interface SetupView : UIView

@property(nonatomic, readonly) UILabel*          titleLabel;
@property(nonatomic, readonly) UILabel*          roomLabel;
@property(nonatomic, readonly) UILabel*          startLabel;
@property(nonatomic, readonly) UILabel*          originLabel;
@property(nonatomic, readonly) UILabel*          bannerLabel;
@property(nonatomic, readonly) UIButton*         takeButton;
@property(nonatomic, readonly) UIButton*         backButton;
@property(nonatomic, readonly) UIButton*         goButton;
@property(nonatomic, readonly) UISwitch*         skipSwitch;
@property(nonatomic, readonly) AppearanceView*   appearanceView;
@property(nonatomic, weak) id<SetupViewDelegate> delegate;

- (void)showValues:(const SetupValues&)values skips:(BOOL)skips choosesAStart:(BOOL)choosesAStart;

- (void)proposeStartWith:(const RoomSetup&)setup text:(const SetupText&)text start:(NSString*)start back:(NSString*)back;

- (void)showRunning;

@end
