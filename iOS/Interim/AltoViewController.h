#import "HardwareMouse.h"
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
@class PrintTrayView;
@class RoomScreensView;

class InputDevices_iOS;
class Run;
class RunCommand;

@protocol AltoViewControllerDelegate <NSObject>

- (void)altoViewControllerDidAskForLobby:(AltoViewController*)controller;

- (void)altoViewControllerDidAskToSave:(AltoViewController*)controller;

@end

@interface AltoViewController : UIViewController <HardwareMouseListener>

@property(nonatomic, readonly) EdgePanelsController*     panels;
@property(nonatomic, weak) id<AltoViewControllerDelegate> delegate;
@property(nonatomic) id<TextSource>                       clipboard;

- (instancetype)initWithScreenView:(AltoScreenView*)screenView panelInfoView:(InfoView*)panelInfoView printTrayView:(PrintTrayView*)printTrayView input:(std::shared_ptr<InputDevices_iOS>)input NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithScreenView:(AltoScreenView*)screenView panelInfoView:(InfoView*)panelInfoView input:(std::shared_ptr<InputDevices_iOS>)input;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)pasteFromClipboard;

- (void)showRoomScreens:(RoomScreensView*)roomScreens;

- (void)followScreenView:(AltoScreenView*)screenView printTrayView:(PrintTrayView*)printTrayView;

- (void)showHelpView:(HelpView*)helpView usingInterimView:(HelpView*)usingInterimView;

- (void)askToLeaveAndThen:(void (^)(void))leave;

- (void)typeText:(NSString*)text;

- (void)offerCommands:(const std::vector<RunCommand>&)commands;

- (void)showBackgroundOf:(const Run&)run inFolder:(const std::string&)folder;

- (void)typeCommandAt:(NSInteger)index;

@end
