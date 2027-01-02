#import "SceneDelegate.h"

#import "InterimBundle.hpp"
#import "Interim_iOS.hpp"
#import "KeptSetups_iOS.hpp"
#import "AltoCardView.h"
#import "AltoScreenView.h"
#import "AltoTitleView.h"
#import "AltoViewController.h"
#import "AppearanceView.h"
#import "DrivesView.h"
#import "HelpPageViewController.h"
#import "HelpView.h"
#import "HelpViews.h"
#import "HostAddressAlert.h"
#import "LobbyPalette.h"
#import "LogSink_iOS.hpp"
#import "PanelPartView.h"
#import "PointerMouse.h"
#import "QuestionViewController.h"
#import "RoomScreensView.h"
#import "RunListViewController.h"
#import "SaveSnapshotViewController.h"
#import "SetupView.h"
#import "SetupViewController.h"
#import "SpeakerEngine.h"
#import "StartChoiceViewController.h"

#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

#include "Room.hpp"
#include "RunCatalogue.hpp"
#include "RunText.hpp"
#include "SetupSetting.hpp"
#include "SetupValues.hpp"
#include "disk/DiskUnit.hpp"
#include "files/LocalResourceFiles.hpp"
#include "files/RunFolderFiles.hpp"
#include "help/HelpPage.hpp"
#include "log/LogText.hpp"
#include "panels/StartText.hpp"
#include "panels/TurnGuide.hpp"
#include "room/RoomCatalogue.hpp"
#include "room/RoomStage.hpp"
#include "room/RoomWiring.hpp"
#include "room/RunRoom.hpp"
#include "running/StartFromScratch.hpp"
#include "running/StartFromSnapshot.hpp"
#include "session/DeviceRandomSource.hpp"
#include "session/HostAddressProposal.hpp"
#include "setup/KeptSetup.hpp"
#include "setup/RoomSetup.hpp"
#include "setup/SetupText.hpp"
#include "snapshots/ChosenDemo.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/SnapshotContents.hpp"
#include "snapshots/UserSnapshots.hpp"

#include <exception>
#include <memory>
#include <string>
#include <vector>

static const NSInteger ALTO_FRAMES_PER_SECOND = 60;
static const CGSize    SMALLEST_PAGE          = { 375, 375 };
static NSString* const SNAPSHOT_FOLDER        = @"Snapshots";
static NSString* const NOT_SAVED              = @"Not saved";
static NSString* const NOT_OPENED             = @"Not opened";
static NSString* const NOT_CHANGED            = @"Drive %ld keeps its pack";
static NSString* const USING_INTERIM          = @"Using Interim";
static NSString* const ABOUT_INTERIM          = @"About Interim";
static NSString* const ENCYCLOPEDIA           = @"Encyclopedia";
static NSString* const MUSEUM_DOOR            = @"museum.html";
static NSString* const HELP_DOOR              = @"#lobbyHelp";
static NSString* const CREDITS_DOOR           = @"#credits";
static NSString* const THE_ALTO               = @"The Xerox Alto";
static NSString* const LOBBY                  = @"Lobby";
static NSString* const BACK                   = @"Back";

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

static DiskUnit unitOf(NSInteger drive) {
  return drive == 0 ? DiskUnit::DP0 : DiskUnit::DP1;
}

static const char* const VERSION_FILE = "shared/version.html";

@interface SceneDelegate () <RunListDelegate, AltoViewControllerDelegate, HostAddressAlertListener, RoomScreensViewDelegate, HelpViewDelegate, UIDocumentPickerDelegate, StartChoiceDelegate, SaveSnapshotViewControllerDelegate, DrivesViewDelegate>
@end

@implementation SceneDelegate {
  LogSink_iOS                     _log;
  std::unique_ptr<RunFolderFiles> _runFolder;
  std::unique_ptr<RunCatalogue>   _catalogue;
  std::unique_ptr<RunFolderFiles> _roomFolder;
  std::unique_ptr<RoomCatalogue>  _rooms;
  std::unique_ptr<RunFolderFiles> _helpFolder;
  LocalResourceFiles              _files;
  std::shared_ptr<Interim_iOS>    _interim;
  AltoViewController*             _alto;
  UINavigationController*         _encyclopedia;
  HelpViews*                      _helpViews;
  RoomScreensView*                _roomScreens;
  PointerMouse*                   _pointerMouse;
  CADisplayLink*                  _displayLink;
  DeviceRandomSource              _random;
  HostAddressAlert*               _hostAddressAlert;
  int                             _cabledRun;
  std::unique_ptr<ChosenDemo>     _entered;
  std::unique_ptr<ChosenDemo>     _chosen;
  std::unique_ptr<RoomSetup>      _setup;
  std::string                     _snapshotName;
  std::unique_ptr<RoomSnapshot>   _taken;
  std::unique_ptr<TurnGuide>      _guide;
}

@synthesize window = _window;

- (instancetype)init {
  self = [super init];
  if (self != nil) {
    _soundEngineMaker = ^{
      return (id<SoundEngine>) [SpeakerEngine engineOverOtherSounds];
    };
    _setupDefaults = NSUserDefaults.standardUserDefaults;
  }
  return self;
}

- (void)scene:(UIScene*)scene
    willConnectToSession:(UISceneSession*)session
                 options:(UISceneConnectionOptions*)connectionOptions {
  _runFolder  = std::make_unique<RunFolderFiles>(InterimBundle::runFolder());
  _catalogue  = std::make_unique<RunCatalogue>(_runFolder.get());
  _roomFolder = std::make_unique<RunFolderFiles>(InterimBundle::roomFolder());
  _rooms      = std::make_unique<RoomCatalogue>(_roomFolder.get());
  _helpFolder = std::make_unique<RunFolderFiles>(InterimBundle::helpFolder());
  _helpViews  = [[HelpViews alloc] initWithFolder:InterimBundle::helpFolder()];
  _log.write(LogText::version(_helpFolder->text(VERSION_FILE)));
  UIWindowScene* windowScene               = (UIWindowScene*) scene;
  windowScene.sizeRestrictions.minimumSize = SMALLEST_PAGE;
  self.window                              = [[UIWindow alloc] initWithWindowScene:windowScene];
  [self showRunList];
  [self.window makeKeyAndVisible];
  [self scene:scene openURLContexts:connectionOptions.URLContexts];
}

- (void)scene:(UIScene*)scene openURLContexts:(NSSet<UIOpenURLContext*>*)contexts {
  UIOpenURLContext* context = contexts.anyObject;
  if (context != nil) {
    [self openSnapshotAt:context.URL];
  }
}

- (void)showRunList {
  RunListViewController* runList = [[RunListViewController alloc] initWithCatalogue:_catalogue.get()
                                                                               rooms:_rooms.get()
                                                                              folder:InterimBundle::rootFolder()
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
  const std::string& file = _rooms->file(index);
  [self enter:_rooms->room(index) file:RoomFile("rooms/" + file, _roomFolder->text(file))];
}

- (void)runListDidAppear:(RunListViewController*)runList {
  [_helpViews getOneReady];
}

- (void)runListDidAskForHelp:(RunListViewController*)runList {
  [self showPage:HelpPage(_helpFolder.get()).usingInterim() title:USING_INTERIM ground:LobbyPalette.background over:runList];
}

- (void)runListDidAskForAboutInterim:(RunListViewController*)runList {
  [self showPage:HelpPage(_helpFolder.get()).aboutInterim() title:ABOUT_INTERIM ground:LobbyPalette.background over:runList];
}

- (void)runListDidAskForAbout:(RunListViewController*)runList {
  [self showPage:HelpPage(_helpFolder.get()).about() title:THE_ALTO ground:LobbyPalette.beige over:runList];
}

- (void)runList:(RunListViewController*)runList didAskToRead:(NSString*)entry {
  [runList.navigationController pushViewController:[self pageOfTheEntry:entry] animated:YES];
}

- (HelpPageViewController*)pageOfTheEntry:(NSString*)entry {
  return [[HelpPageViewController alloc] initWithHelpView:[self helpViewOf:HelpPage(_helpFolder.get()).entry(entry.UTF8String)] title:ENCYCLOPEDIA ground:LobbyPalette.beige];
}

- (void)showPage:(const std::string&)page title:(NSString*)title ground:(UIColor*)ground over:(RunListViewController*)runList {
  HelpPageViewController* controller = [[HelpPageViewController alloc] initWithHelpView:[self helpViewOf:page] title:title ground:ground];
  [runList.navigationController pushViewController:controller animated:YES];
}

- (void)runListDidAskToOpenASnapshot:(RunListViewController*)runList {
  UIDocumentPickerViewController* picker = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[ UTTypeItem ]];
  picker.delegate                        = self;
  [runList presentViewController:picker animated:YES completion:nil];
}

- (void)documentPicker:(UIDocumentPickerViewController*)picker didPickDocumentsAtURLs:(NSArray<NSURL*>*)files {
  __weak SceneDelegate* weakSelf = self;
  NSURL* const          file     = files.firstObject;
  if (picker.presentingViewController == nil) {
    [self openSnapshotAt:file];
    return;
  }
  [picker dismissViewControllerAnimated:YES completion:^{
    [weakSelf openSnapshotAt:file];
  }];
}

- (void)openSnapshotAt:(NSURL*)file {
  const bool isOutside = [file startAccessingSecurityScopedResource];
  try {
    const RoomSnapshot saved(file.fileSystemRepresentation);
    const RoomSnapshot opened = OriginalPacks(InterimBundle::restrictedFolder()).putBackIn(saved, saved.roomFile().room());
    opened.requirePROMs(saved.roomFile().room(), InterimBundle::installedPROMs());
    [self leaveAndStart:opened named:file.lastPathComponent.stringByDeletingPathExtension];
  }
  catch (const std::exception& refused) {
    _log.write(LogText::snapshotRefused(file.lastPathComponent.stringByDeletingPathExtension.UTF8String, refused.what()));
    [self tell:NOT_OPENED because:refused.what()];
  }
  if (isOutside) {
    [file stopAccessingSecurityScopedResource];
  }
}

- (void)leaveAndStart:(const RoomSnapshot&)opened named:(NSString*)name {
  const RoomSnapshot    kept     = opened;
  __weak SceneDelegate* weakSelf = self;
  [self leaveTheRoomAndThen:^{
    [weakSelf startTheRoomOf:kept named:name];
  }];
}

- (void)leaveTheRoomAndThen:(void (^)(void))follow {
  if (_alto == nil) {
    follow();
    return;
  }
  __weak SceneDelegate*     weakSelf = self;
  AltoViewController* const alto     = _alto;
  [self closeTheEncyclopediaAndThen:^{
    [alto askToLeaveAndThen:^{
      [weakSelf altoViewControllerDidAskForLobby:alto];
      follow();
    }];
  }];
}

- (void)startTheRoomOf:(const RoomSnapshot&)opened named:(NSString*)name {
  _entered = nullptr;
  _chosen  = std::make_unique<ChosenDemo>(ChosenDemo::carriedBy(opened));
  _log.write(LogText::startsFromSnapshot(_chosen->room(), name.UTF8String));
  [self start:StartFromSnapshot(opened) from:name.UTF8String called:name.UTF8String help:[self helpOf:opened named:name]];
}

- (std::string)helpOf:(const RoomSnapshot&)opened named:(NSString*)name {
  const HelpPage page(_helpFolder.get(), name.UTF8String);
  if (opened.notes().isEmpty()) {
    return page.of(_chosen->room(), _chosen->name());
  }
  return page.of(_chosen->room(), _chosen->name(), NamedSnapshot(name.UTF8String, name.UTF8String, name.UTF8String, ""), opened.notes());
}

- (void)hostAddressAlert:(HostAddressAlert*)alert didChoose:(int)hostAddress {
  _hostAddressAlert = nil;
  [self startRun:_catalogue->run(_cabledRun).onHostAddress(hostAddress)];
}

- (void)startRun:(const Run&)run {
  [self enter:RunRoom::of(_runFolder.get(), run) file:RoomFile("runs/" + run.file(), _runFolder->text(run.file()))];
}

- (void)enter:(const Room&)room file:(const RoomFile&)file {
  _entered = std::make_unique<ChosenDemo>(file, room);
  _chosen  = std::make_unique<ChosenDemo>(file, room);
  if (![self choosesAStart]) {
    [self startFromScratch];
    return;
  }
  [self askWhereToStart:YES];
}

- (BOOL)choosesAStart {
  return _entered != nullptr && !(_entered->room().snapshotsIn(InterimBundle::restrictedFolder(), &_files).empty() && [self userSnapshots].all().empty());
}

- (void)askWhereToStart:(BOOL)animated {
  const KeptSetup            kept   = [self keptSetups].of(_entered->name());
  StartChoiceViewController* choice = [[StartChoiceViewController alloc] initWithRoom:_entered->room() restricted:InterimBundle::restrictedFolder() proms:InterimBundle::installedPROMs() user:[self userSnapshots] files:&_files delegate:self];
  choice.offersSetup                = !kept.isEmpty() && kept.skips();
  [(UINavigationController*) self.window.rootViewController pushViewController:choice animated:animated];
}

- (KeptSetups_iOS)keptSetups {
  return KeptSetups_iOS(_setupDefaults);
}

- (void)startChoiceDidAskForSetup:(StartChoiceViewController*)choice {
  const std::string    demo    = _entered->name();
  const KeptSetups_iOS setups  = [self keptSetups];
  const KeptSetup      kept    = setups.of(demo);
  const BOOL           isWired = !RoomWiring::of(_entered->room()).isEmpty();
  SetupViewController* setup   = [[SetupViewController alloc] initWithRoom:stringOf(_entered->room().name()) values:kept.values() skips:kept.skips() offersWiring:isWired keep:^(const SetupValues& values, BOOL skips) {
    setups.keep(demo, kept.with(values, skips));
    choice.offersSetup = skips;
  }];
  [choice presentViewController:setup animated:YES completion:nil];
}

- (UserSnapshots)userSnapshots {
  NSString* documents = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES).firstObject;
  return UserSnapshots([documents stringByAppendingPathComponent:SNAPSHOT_FOLDER].fileSystemRepresentation, _chosen->name());
}

- (void)startChoiceDidChooseScratch:(StartChoiceViewController*)choice {
  _chosen = std::make_unique<ChosenDemo>(*_entered);
  [self startFromScratch];
}

- (void)startChoice:(StartChoiceViewController*)choice didOpen:(const RoomSnapshot&)opened of:(const NamedSnapshot&)snapshot {
  _chosen = std::make_unique<ChosenDemo>(_entered->openedWith(opened));
  _log.write(LogText::startsFromSnapshot(_chosen->room(), snapshot.label()));
  [self start:StartFromSnapshot(opened) from:snapshot.file() called:snapshot.name() help:HelpPage(_helpFolder.get(), snapshot.file()).of(_chosen->room(), _chosen->name(), snapshot, opened.notes())];
}

- (void)startFromScratch {
  _log.write(LogText::startsFromScratch(_chosen->room()));
  [self start:StartFromScratch(InterimBundle::restrictedFolder()) from:"" called:"" help:HelpPage(_helpFolder.get()).of(_chosen->room(), _chosen->name())];
}

- (void)start:(const RoomStart&)start from:(const std::string&)snapshotFile called:(const std::string&)snapshotName help:(const std::string&)help {
  [self prepare:start from:snapshotFile called:snapshotName help:help];
  _setup = std::make_unique<RoomSetup>([self setupOfTheRoom]);
  [_alto showSetup:_setup->values() skips:_setup->skips() choosesAStart:[self choosesAStart]];
  if (_setup->asks()) {
    [_alto waitForStartWith:*_setup text:snapshotName.empty() ? SetupText::ofADemo() : SetupText::ofASnapshot() start:[self nameOfTheStart] back:[self choosesAStart] ? BACK : LOBBY];
  }
  else {
    [self begin];
  }
}

- (void)prepare:(const RoomStart&)start from:(const std::string&)snapshotFile called:(const std::string&)snapshotName help:(const std::string&)help {
  _snapshotName  = snapshotName;
  _interim       = std::make_shared<Interim_iOS>(InterimBundle::installedPROMs(), _chosen->room(), start, RoomThreads::LANES, RoomOpening::WAITING, _soundEngineMaker(), &_log);
  _alto          = [[AltoViewController alloc] initWithScreenView:_interim->screenView() input:[self input]];
  _alto.delegate = self;
  _guide         = std::make_unique<TurnGuide>(_helpFolder.get(), _chosen->room(), _chosen->name(), snapshotFile);
  [_alto nameTheRoom:stringOf(_chosen->room().name())];
  [self showHelp:help];
  if (!_chosen->room().entry().empty()) {
    [_alto offerStory];
  }
  self.window.rootViewController = _alto;
  [self showTheRoom];
  [_alto showBackgroundOf:_interim->shownMachine()->run() inFolder:InterimBundle::rootFolder()];
  _interim->showScreens();
}

- (RoomSetup)setupOfTheRoom {
  const SetupValues& proposal = _chosen->room().setup();
  return RoomSetup([self keptSetups].of(_chosen->name()), [self keptSetups].last(), _interim->stage()->isWired() ? proposal : proposal.without(SetupSetting::CABLE_AND_DEVICES));
}

- (NSString*)nameOfTheStart {
  if (!_snapshotName.empty()) {
    return stringOf(_snapshotName);
  }
  return [self choosesAStart] ? stringOf(StartText::fromScratch()) : @"";
}

- (void)begin {
  [self keepTheSetup];
  _interim->begin();
  _pointerMouse = [[PointerMouse alloc] initWithPage:_alto.view screenView:_interim->screenView() pointer:[self pointer]];
  [self roomScreensDidChangeFocus:_roomScreens];
  [_alto openTheHelp];
  _displayLink                          = [CADisplayLink displayLinkWithTarget:self selector:@selector(step)];
  _displayLink.preferredFramesPerSecond = ALTO_FRAMES_PER_SECOND;
  [_displayLink addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];
}

- (SetupValues)chosenSetup {
  return [_alto.setupView.appearanceView values];
}

- (void)keepTheSetup {
  const SetupValues values = [self chosenSetup];
  [self keptSetups].keep(_chosen->name(), _setup->started(values, _alto.setupView.skipSwitch.on));
  _interim->switchHardwareSoundTo(values.isOn(SetupSetting::HARDWARE_SOUND));
  _interim->switchFansAndMotorsTo(values.isOn(SetupSetting::FANS_AND_MOTORS));
}

- (void)showHelp:(const std::string&)page {
  const HelpPage pages(_helpFolder.get());
  HelpView*      helpView = [self helpViewOf:page];
  [_alto showDescriptionView:[self helpViewOf:pages.descriptionOf(_chosen->room(), _chosen->name())] helpView:helpView usingInterimView:[self helpViewOf:pages.usingInterim()]];
}

- (HelpView*)helpViewOf:(const std::string&)page {
  HelpView* helpView = [_helpViews viewOf:page];
  helpView.delegate  = self;
  return helpView;
}

- (void)helpView:(HelpView*)helpView didAskToType:(NSString*)text onMachine:(NSInteger)machine {
  [_roomScreens focusMachine:machine];
  [_alto typeText:text];
}

- (void)helpView:(HelpView*)helpView didAskForTurn:(NSInteger)turn {
  if (_roomScreens == nil || !_guide->has((int) turn) || !_guide->guides(_guide->machineOf((int) turn))) {
    return;
  }
  _guide->goTo((int) turn);
  [_alto showTurn:turn];
  [_roomScreens focusMachine:_guide->machineOf((int) turn)];
  [_roomScreens openCardOfMachine:_guide->machineOf((int) turn)];
}

- (void)roomScreens:(RoomScreensView*)roomScreens willOpenCard:(AltoCardView*)card ofMachine:(NSInteger)machine {
  if (_guide->guides((int) machine)) {
    [self showTheTurnOfMachine:(int) machine in:card];
  }
  if (card.moreCommandsPart.body == nil && !_guide->moreCommands((int) machine).empty()) {
    [card showMoreCommands:[self helpViewOf:_guide->moreCommands((int) machine)]];
  }
}

- (void)showTheTurnOfMachine:(int)machine in:(AltoCardView*)card {
  NSString* turn = stringOf(_guide->title(machine));
  if (![card showsTurn:turn]) {
    [card showTurn:turn steps:[self helpViewOf:_guide->steps(machine)]];
  }
}

- (void)helpView:(HelpView*)helpView didAskToRead:(NSString*)entry {
  [self read:entry];
}

- (void)read:(NSString*)entry {
  if (_alto == nil) {
    [(UINavigationController*) self.window.rootViewController pushViewController:[self pageOfTheEntry:entry] animated:YES];
  }
  else if (_encyclopedia != nil) {
    [_encyclopedia pushViewController:[self pageOfTheEntry:entry] animated:YES];
  }
  else {
    [self readOverTheRoom:[self pageOfTheEntry:entry]];
  }
}

- (void)readOverTheRoom:(HelpPageViewController*)page {
  page.navigationItem.leftBarButtonItem = [[UIBarButtonItem alloc] initWithBarButtonSystemItem:UIBarButtonSystemItemClose target:self action:@selector(closeTheEncyclopedia)];
  _encyclopedia                         = [[UINavigationController alloc] initWithRootViewController:page];
  _encyclopedia.modalPresentationStyle  = UIModalPresentationFullScreen;
  [_alto presentViewController:_encyclopedia animated:YES completion:nil];
}

- (void)closeTheEncyclopedia {
  [self closeTheEncyclopediaAndThen:^{}];
}

- (void)closeTheEncyclopediaAndThen:(void (^)(void))follow {
  if (_encyclopedia == nil) {
    follow();
    return;
  }
  _encyclopedia = nil;
  [_alto dismissViewControllerAnimated:YES completion:follow];
}

- (void)helpView:(HelpView*)helpView didAskToOpen:(NSString*)demo {
  __weak SceneDelegate* weakSelf = self;
  for (int index = 0; index < _catalogue->size(); index++) {
    if ("runs/" + _catalogue->run(index).file() == demo.UTF8String) {
      [self closeTheEncyclopediaAndThen:^{
        [weakSelf openTheDemoAt:index];
      }];
    }
  }
}

- (void)helpView:(HelpView*)helpView didAskToEnter:(NSString*)place {
  RunListViewController* runList = (RunListViewController*) ((UINavigationController*) self.window.rootViewController).viewControllers.firstObject;
  if ([place isEqualToString:MUSEUM_DOOR]) {
    [self runListDidAskForAbout:runList];
  }
  else if ([place isEqualToString:HELP_DOOR]) {
    [self runListDidAskForHelp:runList];
  }
  else if ([place isEqualToString:CREDITS_DOOR]) {
    [runList showCredits];
  }
}

- (void)helpView:(HelpView*)helpView didAskToBrowse:(NSURL*)site {
  [UIApplication.sharedApplication openURL:site options:@{} completionHandler:nil];
}

- (void)openTheDemoAt:(int)index {
  const Run&                     run     = _catalogue->run(index);
  const std::vector<std::string> missing = run.missingPacksIn(InterimBundle::restrictedFolder(), &_files);
  if (!missing.empty()) {
    [self explain:missing of:run];
    return;
  }
  __weak SceneDelegate* weakSelf = self;
  [self leaveTheRoomAndThen:^{
    [weakSelf startTheDemoAt:index];
  }];
}

- (void)startTheDemoAt:(int)index {
  [self startRun:_catalogue->run(index)];
}

- (void)explain:(const std::vector<std::string>&)missing of:(const Run&)run {
  _log.write(LogText::notStarted(RunText::builtWithout(missing)));
  [self tell:[NSString stringWithUTF8String:run.name().c_str()] because:RunText::missingPacks(missing).c_str()];
}

- (std::shared_ptr<RoomInput>)input {
  return std::shared_ptr<RoomInput>(_interim, _interim->input());
}

- (std::shared_ptr<Pointer>)pointer {
  return std::shared_ptr<Pointer>(_interim, _interim->pointer());
}

- (void)showTheRoom {
  NSMutableArray<AltoScreenView*>*   screenViews = [NSMutableArray array];
  NSMutableArray<AltoTitleView*>*    titles      = [NSMutableArray array];
  NSMutableArray<AltoCardView*>*     cards       = [NSMutableArray array];
  NSMutableArray<DeviceLightsView*>* lights      = [NSMutableArray array];
  NSMutableArray<HyTypePaperView*>*  papers      = [NSMutableArray array];
  for (int machine = 0; machine < _interim->size(); machine++) {
    [screenViews addObject:_interim->machine(machine)->screenView()];
    [titles addObject:_interim->machine(machine)->titleView()];
    [titles.lastObject nameTheSnapshot:stringOf(_snapshotName)];
    [cards addObject:_interim->machine(machine)->cardView()];
    [cards.lastObject nameTheSnapshot:stringOf(_snapshotName)];
    cards.lastObject.drivesView.delegate = self;
    [lights addObject:_interim->machine(machine)->lightsView()];
    [papers addObject:_interim->machine(machine)->paperView()];
  }
  _roomScreens             = [[RoomScreensView alloc] initWithScreenViews:screenViews titles:titles cards:cards stage:std::shared_ptr<RoomStage>(_interim, _interim->stage())];
  _roomScreens.delegate    = self;
  _roomScreens.lightsViews = lights;
  _roomScreens.paperViews  = papers;
  [_alto showRoomScreens:_roomScreens];
  [self roomScreensDidChangeFocus:_roomScreens];
}

- (void)roomScreensDidChangeFocus:(RoomScreensView*)roomScreens {
  AltoScreenView* focused = _interim->stage()->focused().has_value() ? _interim->screenView() : nil;
  [_alto followScreenView:focused];
  [_pointerMouse followScreenView:focused pointer:[self pointer]];
  [_alto offerCommands:_interim->offeredCommands()];
}

- (void)roomScreens:(RoomScreensView*)roomScreens didAskForPower:(BOOL)on ofMachine:(NSInteger)machine {
  if (on) {
    _interim->powerOn((int) machine);
    return;
  }
  __weak SceneDelegate* weakSelf = self;
  [_alto askToPowerOff:_chosen->room().machine((int) machine).label() andThen:^{
    [weakSelf powerOffMachine:(int) machine];
  }];
}

- (void)powerOffMachine:(int)machine {
  if (_interim != nullptr) {
    _interim->powerOff(machine);
  }
}

- (int)machineOfDrives:(DrivesView*)drives {
  int machine = 0;
  while (_interim->machine(machine)->cardView().drivesView != drives) {
    machine++;
  }
  return machine;
}

- (void)drives:(DrivesView*)drives didChoose:(NSURL*)file forDrive:(NSInteger)drive {
  const bool isOutside = [file startAccessingSecurityScopedResource];
  try {
    _interim->changePack([self machineOfDrives:drives], unitOf(drive), file.fileSystemRepresentation);
    [drives showPack:file.lastPathComponent fromFilesInDrive:drive];
    [_roomScreens showTheStage];
  }
  catch (const std::exception& refused) {
    [self tell:[NSString stringWithFormat:NOT_CHANGED, (long) drive] because:refused.what()];
  }
  if (isOutside) {
    [file stopAccessingSecurityScopedResource];
  }
}

- (NSData*)drives:(DrivesView*)drives packOfDrive:(NSInteger)drive {
  const std::vector<unsigned char> image = _interim->packImage([self machineOfDrives:drives], unitOf(drive));
  return [NSData dataWithBytes:image.data() length:image.size()];
}

- (void)drivesDidAskToStartFromThePack:(DrivesView*)drives {
  _interim->startAgain([self machineOfDrives:drives]);
}

- (void)altoViewControllerDidAskForLobby:(AltoViewController*)controller {
  [_displayLink invalidate];
  _displayLink  = nil;
  _interim->switchOff();
  _pointerMouse = nil;
  _alto         = nil;
  _encyclopedia = nil;
  _roomScreens  = nil;
  [self showRunList];
  _interim = nullptr;
}

- (void)altoViewControllerDidChangeSetup:(AltoViewController*)controller {
  [self keepTheSetup];
}

- (void)altoViewControllerDidAskToStart:(AltoViewController*)controller {
  [_alto start];
  [self begin];
}

- (void)altoViewControllerDidAskToGoBack:(AltoViewController*)controller {
  const BOOL choosesAStart = [self choosesAStart];
  [self altoViewControllerDidAskForLobby:controller];
  if (choosesAStart) {
    [self askWhereToStart:NO];
  }
}

- (void)altoViewControllerDidAskForTheStory:(AltoViewController*)controller {
  [self read:[NSString stringWithUTF8String:_chosen->room().entry().c_str()]];
}

- (void)altoViewControllerDidAskToSave:(AltoViewController*)controller {
  try {
    _taken = std::make_unique<RoomSnapshot>(_interim->snapshot().withRoomFile(_chosen->file().withSetup([self chosenSetup])));
  }
  catch (const std::exception& refused) {
    _log.write(LogText::snapshotNotSaved(refused.what()));
    [self tell:NOT_SAVED because:refused.what()];
    return;
  }
  NSString* const             proposal = [SaveSnapshotViewController proposalOf:[NSString stringWithUTF8String:_chosen->name().c_str()] at:NSDate.date];
  SaveSnapshotViewController* question = [[SaveSnapshotViewController alloc] initWithProposal:proposal delegate:self];
  UINavigationController*     sheet    = [[UINavigationController alloc] initWithRootViewController:question];
  sheet.modalPresentationStyle         = UIModalPresentationFormSheet;
  [_alto presentViewController:sheet animated:YES completion:nil];
}

- (void)altoViewControllerDidAskToPauseOrResume:(AltoViewController*)controller {
  if (_interim->isPaused()) {
    _interim->resume();
  }
  else {
    _interim->pause();
  }
  [_alto showPaused:_interim->isPaused()];
}

- (void)saveSnapshot:(SaveSnapshotViewController*)controller didChoose:(NSString*)label withNotes:(const SnapshotNotes&)notes withDisks:(BOOL)disks withROMs:(BOOL)roms {
  if (_taken == nullptr) {
    return;
  }
  const std::unique_ptr<RoomSnapshot> taken    = std::move(_taken);
  __weak SceneDelegate* const         weakSelf = self;
  NSString*                           refusal  = nil;
  try {
    const SnapshotContents contents(disks, roms, notes);
    [self userSnapshots].save(label.UTF8String, contents.chosenFrom(*taken, _chosen->room(), OriginalPacks(InterimBundle::restrictedFolder())));
    _log.write(LogText::snapshotSaved(label.UTF8String));
  }
  catch (const std::exception& refused) {
    _log.write(LogText::snapshotNotSaved(refused.what()));
    refusal = [NSString stringWithUTF8String:refused.what()];
  }
  [_alto dismissViewControllerAnimated:YES completion:^{
    if (refusal != nil) {
      [weakSelf tell:NOT_SAVED because:refusal.UTF8String];
    }
  }];
}

- (void)saveSnapshotDidCancel:(SaveSnapshotViewController*)controller {
  _taken = nullptr;
  [_alto dismissViewControllerAnimated:YES completion:nil];
}

- (void)tell:(NSString*)title because:(const char*)reason {
  [self.window.rootViewController presentViewController:[QuestionViewController telling:title because:[NSString stringWithUTF8String:reason]] animated:YES completion:nil];
}

- (void)sceneDidDisconnect:(UIScene*)scene {
  [_displayLink invalidate];
}

- (void)step {
  _interim->step();
}

@end
