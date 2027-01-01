#import "HardwareMouse.h"
#import "TextSource.h"

#import <UIKit/UIKit.h>

#include "SetupValues.hpp"

#include <memory>
#include <string>
#include <vector>

@class AltoScreenView;
@class AltoViewController;
@class EdgePanelsController;
@class HelpView;
@class InfoView;
@class PausedView;
@class RoomScreensView;
@class SetupView;

class RoomInput;
class RoomSetup;
class Run;
class RunCommand;
class SetupText;

@protocol AltoViewControllerDelegate <NSObject>

- (void)altoViewControllerDidAskForLobby:(AltoViewController*)controller;

- (void)altoViewControllerDidAskToSave:(AltoViewController*)controller;

- (void)altoViewControllerDidAskToPauseOrResume:(AltoViewController*)controller;

- (void)altoViewControllerDidAskForTheStory:(AltoViewController*)controller;

- (void)altoViewControllerDidChangeSetup:(AltoViewController*)controller;

- (void)altoViewControllerDidAskToStart:(AltoViewController*)controller;

- (void)altoViewControllerDidAskToGoBack:(AltoViewController*)controller;

@end

@interface AltoViewController : UIViewController <HardwareMouseListener>

@property(nonatomic, readonly) EdgePanelsController*         panels;
@property(nonatomic, readonly) PausedView*                   pausedView;
@property(nonatomic, readonly) UILongPressGestureRecognizer* hold;
@property(nonatomic, readonly) BOOL                          hidesTheRoomButton;
@property(nonatomic, readonly) SetupView*                    setupView;
@property(nonatomic, readonly) BOOL                          isWaiting;
@property(nonatomic, weak) id<AltoViewControllerDelegate>    delegate;
@property(nonatomic) id<TextSource>                          clipboard;

- (instancetype)initWithScreenView:(AltoScreenView*)screenView panelInfoView:(InfoView*)panelInfoView input:(std::shared_ptr<RoomInput>)input NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)pasteFromClipboard;

- (void)nameTheRoom:(NSString*)name;

- (void)showSetup:(const SetupValues&)values skips:(BOOL)skips choosesAStart:(BOOL)choosesAStart;

- (void)waitForStartWith:(const RoomSetup&)setup text:(const SetupText&)text start:(NSString*)start back:(NSString*)back;

- (void)start;

- (void)openSetup;

- (void)closeSetup;

- (void)showTurn:(NSInteger)turn;

- (void)showRoomScreens:(RoomScreensView*)roomScreens;

- (void)followScreenView:(AltoScreenView*)screenView;

- (void)showHelpView:(HelpView*)helpView usingInterimView:(HelpView*)usingInterimView;

- (void)openTheHelpOn:(NSString*)section;

- (void)offerStory;

- (void)showPaused:(BOOL)paused;

- (void)openTheHelp;

- (void)askToLeaveAndThen:(void (^)(void))leave;

- (void)askToPowerOff:(const std::string&)alto andThen:(void (^)(void))powerOff;

- (void)typeText:(NSString*)text;

- (void)offerCommands:(const std::vector<RunCommand>&)commands;

- (void)showBackgroundOf:(const Run&)run inFolder:(const std::string&)folder;

- (void)typeCommandAt:(NSInteger)index;

- (void)hideTheRoomButtonOrBringItBack;

- (void)heldStill:(UILongPressGestureRecognizer*)hold;

- (void)pointerIsAt:(CGPoint)point;

@end
