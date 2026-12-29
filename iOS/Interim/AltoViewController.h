#import "HardwareMouse.h"
#import "MonitorSource.h"
#import "TextSource.h"

#import <UIKit/UIKit.h>

#include <memory>
#include <string>
#include <vector>

@class AltoScreenView;
@class AltoViewController;
@class EdgePanelsController;
@class HelpView;
@class InfoView;
@class MonitorViewController;
@class PausedView;
@class RoomScreensView;

class MonitorChoice;
class RoomInput;
class Run;
class RunCommand;

@protocol AltoViewControllerDelegate <NSObject>

- (void)altoViewControllerDidAskForLobby:(AltoViewController*)controller;

- (void)altoViewControllerDidAskToSave:(AltoViewController*)controller;

- (void)altoViewControllerDidAskToPauseOrResume:(AltoViewController*)controller;

- (void)altoViewControllerDidAskForTheStory:(AltoViewController*)controller;

@end

@interface AltoViewController : UIViewController <HardwareMouseListener>

@property(nonatomic, readonly) EdgePanelsController*         panels;
@property(nonatomic, readonly) PausedView*                   pausedView;
@property(nonatomic, readonly) UILongPressGestureRecognizer* hold;
@property(nonatomic, readonly) BOOL                          isAltosOnly;
@property(nonatomic, weak) id<AltoViewControllerDelegate>    delegate;
@property(nonatomic) id<TextSource>                          clipboard;
@property(nonatomic, readonly) MonitorViewController*        monitor;
@property(nonatomic) id<MonitorSource>                       monitorSource;

- (instancetype)initWithScreenView:(AltoScreenView*)screenView panelInfoView:(InfoView*)panelInfoView input:(std::shared_ptr<RoomInput>)input NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)pasteFromClipboard;

- (void)nameTheRoom:(NSString*)name;

- (void)showTurn:(NSInteger)turn;

- (void)showRoomScreens:(RoomScreensView*)roomScreens;

- (void)followScreenView:(AltoScreenView*)screenView;

- (void)showHelpView:(HelpView*)helpView usingInterimView:(HelpView*)usingInterimView;

- (void)offerStory;

- (void)showPaused:(BOOL)paused;

- (void)openTheHelp;

- (void)askToLeaveAndThen:(void (^)(void))leave;

- (void)askToPowerOff:(const std::string&)alto andThen:(void (^)(void))powerOff;

- (void)typeText:(NSString*)text;

- (void)offerCommands:(const std::vector<RunCommand>&)commands;

- (void)showBackgroundOf:(const Run&)run inFolder:(const std::string&)folder;

- (void)typeCommandAt:(NSInteger)index;

- (void)enterAltosOnly;

- (void)chooseOnTheMonitor:(const MonitorChoice&)choice;

- (void)enterOrLeaveAltosOnly;

- (void)heldStill:(UILongPressGestureRecognizer*)hold;

- (void)pointerIsAt:(CGPoint)point;

@end
