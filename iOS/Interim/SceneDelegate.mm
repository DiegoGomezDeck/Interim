#import "SceneDelegate.h"

#import "InterimBundle.hpp"
#import "Interim_iOS.hpp"
#import "AltoCardView.h"
#import "AltoScreenView.h"
#import "AltoViewController.h"
#import "HelpView.h"
#import "HostAddressAlert.h"
#import "PointerMouse.h"
#import "RoomScreensView.h"
#import "RunListViewController.h"
#import "StartChoiceViewController.h"

#include "Room.hpp"
#include "RunCatalogue.hpp"
#include "files/LocalResourceFiles.hpp"
#include "files/RunFolderFiles.hpp"
#include "help/HelpPage.hpp"
#include "room/RoomCatalogue.hpp"
#include "room/RoomStage.hpp"
#include "room/RunRoom.hpp"
#include "running/StartFromScratch.hpp"
#include "running/StartFromSnapshot.hpp"
#include "session/DeviceRandomSource.hpp"
#include "session/HostAddressProposal.hpp"

#include <memory>
#include <string>

static const NSInteger ALTO_FRAMES_PER_SECOND = 60;
static const CGSize    SMALLEST_PAGE          = { 375, 375 };

@interface SceneDelegate () <RunListDelegate, AltoViewControllerDelegate, HostAddressAlertListener, RoomScreensViewDelegate, HelpViewDelegate, StartChoiceDelegate>
@end

@implementation SceneDelegate {
  std::unique_ptr<RunFolderFiles> _runFolder;
  std::unique_ptr<RunCatalogue>   _catalogue;
  std::unique_ptr<RunFolderFiles> _roomFolder;
  std::unique_ptr<RoomCatalogue>  _rooms;
  std::unique_ptr<RunFolderFiles> _helpFolder;
  LocalResourceFiles              _files;
  std::shared_ptr<Interim_iOS>    _interim;
  AltoViewController*             _alto;
  RoomScreensView*                _roomScreens;
  PointerMouse*                   _pointerMouse;
  CADisplayLink*                  _displayLink;
  DeviceRandomSource              _random;
  HostAddressAlert*               _hostAddressAlert;
  int                             _cabledRun;
  std::unique_ptr<Room>           _chosenRoom;
  std::string                     _chosenDemo;
}

@synthesize window = _window;

- (void)scene:(UIScene*)scene
    willConnectToSession:(UISceneSession*)session
                 options:(UISceneConnectionOptions*)connectionOptions {
  _runFolder  = std::make_unique<RunFolderFiles>(InterimBundle::runFolder());
  _catalogue  = std::make_unique<RunCatalogue>(_runFolder.get());
  _roomFolder = std::make_unique<RunFolderFiles>(InterimBundle::roomFolder());
  _rooms      = std::make_unique<RoomCatalogue>(_roomFolder.get());
  _helpFolder = std::make_unique<RunFolderFiles>(InterimBundle::helpFolder());
  UIWindowScene* windowScene               = (UIWindowScene*) scene;
  windowScene.sizeRestrictions.minimumSize = SMALLEST_PAGE;
  self.window                              = [[UIWindow alloc] initWithWindowScene:windowScene];
  [self showRunList];
  [self.window makeKeyAndVisible];
}

- (void)showRunList {
  RunListViewController* runList = [[RunListViewController alloc] initWithCatalogue:_catalogue.get()
                                                                               rooms:_rooms.get()
                                                                          restricted:InterimBundle::restrictedFolder()
                                                                               files:&_files
                                                                            delegate:self];
  self.window.rootViewController = [[UINavigationController alloc] initWithRootViewController:runList];
}

- (void)runList:(RunListViewController*)runList didChooseRunAt:(int)index {
  const Run& run = _catalogue->run(index);
  if (!run.isOnUDPCable()) {
    [self startRun:run];
    return;
  }
  _cabledRun        = index;
  _hostAddressAlert = [[HostAddressAlert alloc] initWithProposal:HostAddressProposal::of(run, &_random) listener:self];
  [runList presentViewController:_hostAddressAlert.controller animated:YES completion:nil];
}

- (void)runList:(RunListViewController*)runList didChooseRoomAt:(int)index {
  [self enter:_rooms->room(index) demo:"rooms/" + _rooms->file(index)];
}

- (void)hostAddressAlert:(HostAddressAlert*)alert didChoose:(int)hostAddress {
  _hostAddressAlert = nil;
  [self startRun:_catalogue->run(_cabledRun).onHostAddress(hostAddress)];
}

- (void)startRun:(const Run&)run {
  [self enter:RunRoom::of(_runFolder.get(), run) demo:"runs/" + run.file()];
}

- (void)enter:(const Room&)room demo:(const std::string&)demo {
  _chosenRoom = std::make_unique<Room>(room);
  _chosenDemo = demo;
  if (room.snapshotsIn(InterimBundle::restrictedFolder(), &_files).empty()) {
    [self startFromScratch];
    return;
  }
  StartChoiceViewController* choice = [[StartChoiceViewController alloc] initWithRoom:room restricted:InterimBundle::restrictedFolder() files:&_files delegate:self];
  [(UINavigationController*) self.window.rootViewController pushViewController:choice animated:YES];
}

- (void)startChoiceDidChooseScratch:(StartChoiceViewController*)choice {
  [self startFromScratch];
}

- (void)startChoice:(StartChoiceViewController*)choice didOpen:(const RoomSnapshot&)opened of:(const NamedSnapshot&)snapshot {
  [self start:StartFromSnapshot(opened) help:HelpPage(_helpFolder.get()).of(*_chosenRoom, _chosenDemo, snapshot)];
}

- (void)startFromScratch {
  [self start:StartFromScratch(InterimBundle::restrictedFolder()) help:HelpPage(_helpFolder.get()).of(*_chosenRoom, _chosenDemo)];
}

- (void)start:(const RoomStart&)start help:(const std::string&)help {
  _interim                       = std::make_shared<Interim_iOS>(InterimBundle::promFolder(), *_chosenRoom, start, RoomThreads::LANES);
  _alto                          = [[AltoViewController alloc] initWithScreenView:_interim->screenView() panelInfoView:_interim->panelInfoView()
                                                                     printTrayView:_interim->printTrayView() input:[self input]];
  _alto.delegate                 = self;
  [self showHelp:help];
  self.window.rootViewController = _alto;
  _pointerMouse                  = [[PointerMouse alloc] initWithPage:_alto.view screenView:_interim->screenView() pointer:[self pointer]];
  [self showTheRoom];
  [_alto showBackgroundOf:_interim->shownMachine()->run() inFolder:InterimBundle::rootFolder()];
  _displayLink                   = [CADisplayLink displayLinkWithTarget:self selector:@selector(step)];
  _displayLink.preferredFramesPerSecond = ALTO_FRAMES_PER_SECOND;
  [_displayLink addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];
}

- (void)showHelp:(const std::string&)page {
  HelpView* helpView = [[HelpView alloc] initWithPage:page folder:InterimBundle::helpFolder()];
  helpView.delegate  = self;
  [_alto showHelpView:helpView];
}

- (void)helpView:(HelpView*)helpView didAskToType:(NSString*)text onMachine:(NSInteger)machine {
  [_roomScreens focusMachine:machine];
  [_alto typeText:text];
}

- (std::shared_ptr<InputDevices_iOS>)input {
  return std::shared_ptr<InputDevices_iOS>(_interim, _interim->input());
}

- (std::shared_ptr<Pointer>)pointer {
  return std::shared_ptr<Pointer>(_interim, _interim->pointer());
}

- (void)showTheRoom {
  NSMutableArray<AltoScreenView*>* screenViews = [NSMutableArray array];
  NSMutableArray<NSString*>*       labels      = [NSMutableArray array];
  NSMutableArray<AltoCardView*>*   cards       = [NSMutableArray array];
  for (int machine = 0; machine < _interim->size(); machine++) {
    [screenViews addObject:_interim->machine(machine)->screenView()];
    [labels addObject:[NSString stringWithUTF8String:_interim->machine(machine)->label().c_str()]];
    [cards addObject:_interim->machine(machine)->cardView()];
  }
  _roomScreens          = [[RoomScreensView alloc] initWithScreenViews:screenViews labels:labels cards:cards stage:std::shared_ptr<RoomStage>(_interim, _interim->stage())];
  _roomScreens.delegate = self;
  [_alto showRoomScreens:_roomScreens];
  [self roomScreensDidChangeFocus:_roomScreens];
}

- (void)roomScreensDidChangeFocus:(RoomScreensView*)roomScreens {
  AltoScreenView* focused = _interim->stage()->focused().has_value() ? _interim->screenView() : nil;
  [_alto followScreenView:focused printTrayView:_interim->printTrayView()];
  [_pointerMouse followScreenView:focused pointer:[self pointer]];
  [_alto offerCommandsOf:_interim->shownMachine()->run()];
}

- (void)roomScreens:(RoomScreensView*)roomScreens didAskToType:(NSString*)text {
  [_alto typeText:text];
}

- (void)altoViewControllerDidAskForRuns:(AltoViewController*)controller {
  [_displayLink invalidate];
  _displayLink  = nil;
  _interim->switchOff();
  _pointerMouse = nil;
  _alto         = nil;
  _roomScreens  = nil;
  [self showRunList];
  _interim = nullptr;
}

- (void)sceneDidDisconnect:(UIScene*)scene {
  [_displayLink invalidate];
}

- (void)step {
  _interim->step();
}

@end
