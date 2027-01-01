#import "StartChoiceViewController.h"

#import "LobbyPalette.h"
#import "LogSink_iOS.hpp"
#import "SnapshotScreenImages.hpp"

#import <dispatch/dispatch.h>

#include "ResourceFiles.hpp"
#include "Room.hpp"
#include "files/InstalledPROMs.hpp"
#include "log/LogText.hpp"
#include "panels/MarkedText.hpp"
#include "panels/StartText.hpp"
#include "setup/SetupText.hpp"
#include "snapshots/OfferedSnapshots.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/UserSnapshots.hpp"

#include <exception>
#include <memory>
#include <string>

static NSString* const   CELL            = @"Start";
static NSString* const   QUESTION        = @"Choose where to start";
static NSString* const   POWER           = @"power";
static NSString* const   YOURS           = @"Your snapshots";
static NSString* const   MORE            = @"ellipsis.circle";
static NSString* const   CARE_OF         = @"Export or delete ";
static NSString* const   EXPORT          = @"Export";
static NSString* const   DELETE          = @"Delete";
static NSString* const   SHARE           = @"square.and.arrow.up";
static NSString* const   TRASH           = @"trash";
static NSString* const   NOT_OPENED      = @"Not opened: ";
static NSString* const   SCREEN_OF       = @"Screen of ";
static NSString* const   ALTO            = @"Alto ";
static NSString* const   LINE            = @"\n";
static NSString* const   SPACE           = @" ";
static const char* const QUEUE           = "Interim.snapshotScreens";
static const NSInteger   SCRATCH_SECTION = 0;
static const NSInteger   NAMED_SECTION   = 1;
static const CGFloat     ICON_POINTS     = 28;
static const CGFloat     MORE_SIDE       = 44;

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation StartChoiceViewController {
  std::unique_ptr<const Room>           _room;
  std::unique_ptr<const UserSnapshots>  _user;
  const ResourceFiles*                  _files;
  std::unique_ptr<const OriginalPacks>  _packs;
  std::unique_ptr<const InstalledPROMs> _proms;
  std::unique_ptr<OfferedSnapshots>     _named;
  std::unique_ptr<OfferedSnapshots>     _saved;
  __weak id<StartChoiceDelegate>        _delegate;
  dispatch_queue_t                      _reading;
  NSMutableDictionary<NSString*, NSArray<UIImage*>*>* _screens;
  NSMutableDictionary<NSString*, NSString*>*          _notes;
}

- (instancetype)initWithRoom:(const Room&)room
                  restricted:(const std::string&)restricted
                       proms:(const InstalledPROMs&)proms
                        user:(const UserSnapshots&)user
                       files:(const ResourceFiles*)files
                    delegate:(id<StartChoiceDelegate>)delegate {
  self = [super initWithTitle:textOf(room.name())];
  if (self) {
    _room      = std::make_unique<const Room>(room);
    _user      = std::make_unique<const UserSnapshots>(user);
    _files     = files;
    _packs     = std::make_unique<const OriginalPacks>(restricted);
    _proms     = std::make_unique<const InstalledPROMs>(proms);
    _named     = std::make_unique<OfferedSnapshots>(room, restricted, *_packs, *_proms, files);
    _delegate  = delegate;
    _reading   = dispatch_queue_create(QUEUE, dispatch_queue_attr_make_with_qos_class(DISPATCH_QUEUE_SERIAL, QOS_CLASS_USER_INITIATED, 0));
    _screens   = [NSMutableDictionary dictionary];
    _notes     = [NSMutableDictionary dictionary];
    [self listTheUsers];
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  [self.tableView registerClass:UITableViewCell.class forCellReuseIdentifier:CELL];
  [self readEachOf:*_named];
  [self readEachOf:*_saved];
}

- (void)readEachOf:(const OfferedSnapshots&)offered {
  __weak StartChoiceViewController* const weakSelf = self;
  for (int index = 0; index < offered.size(); index++) {
    const std::string file = offered.file(index);
    dispatch_async(_reading, ^{
      if (weakSelf != nil) {
        [StartChoiceViewController read:file for:weakSelf];
      }
    });
  }
}

+ (void)read:(const std::string&)file for:(StartChoiceViewController*)choice {
  try {
    const RoomSnapshot                      saved(file);
    NSArray<UIImage*>* const                screens  = SnapshotScreenImages::of(saved);
    NSString* const                         notes    = textOf(saved.notes().text());
    NSString* const                         name     = textOf(file);
    __weak StartChoiceViewController* const weakSelf = choice;
    dispatch_async(dispatch_get_main_queue(), ^{
      [weakSelf showScreens:screens notes:notes ofFile:name];
    });
  }
  catch (const std::exception& refused) {
    LogSink_iOS().write(LogText::snapshotRefused(file, refused.what()));
  }
}

- (void)showScreens:(NSArray<UIImage*>*)screens notes:(NSString*)notes ofFile:(NSString*)file {
  _screens[file] = screens;
  _notes[file]   = notes;
  [self.tableView reconfigureRowsAtIndexPaths:self.tableView.indexPathsForVisibleRows ?: @[]];
}

- (void)setOffersSetup:(BOOL)offersSetup {
  _offersSetup = offersSetup;
  self.navigationItem.rightBarButtonItem = offersSetup ? [[UIBarButtonItem alloc] initWithTitle:textOf(SetupText::title()) style:UIBarButtonItemStylePlain target:self action:@selector(askForSetup)] : nil;
}

- (void)askForSetup {
  [_delegate startChoiceDidAskForSetup:self];
}

- (void)listTheUsers {
  _saved = std::make_unique<OfferedSnapshots>(_room->withSnapshots(_user->all()), _user->folder(), *_packs, *_proms, _files);
}

- (NSInteger)numberOfSectionsInTableView:(UITableView*)tableView {
  return NAMED_SECTION + (_named->size() > 0 ? 1 : 0) + (_saved->size() > 0 ? 1 : 0);
}

- (bool)isOfTheUser:(NSInteger)section {
  return section > SCRATCH_SECTION && [self offeredIn:section] == _saved.get();
}

- (OfferedSnapshots*)offeredIn:(NSInteger)section {
  return section == NAMED_SECTION && _named->size() > 0 ? _named.get() : _saved.get();
}

- (NSString*)tableView:(UITableView*)tableView titleForHeaderInSection:(NSInteger)section {
  if (section == SCRATCH_SECTION) {
    return QUESTION;
  }
  return [self isOfTheUser:section] ? YOURS : textOf(StartText::snapshots());
}

- (NSInteger)tableView:(UITableView*)tableView numberOfRowsInSection:(NSInteger)section {
  return section == SCRATCH_SECTION ? 1 : [self offeredIn:section]->size();
}

- (bool)isScratch:(NSIndexPath*)indexPath {
  return indexPath.section == SCRATCH_SECTION;
}

- (UITableViewCell*)tableView:(UITableView*)tableView cellForRowAtIndexPath:(NSIndexPath*)indexPath {
  UITableViewCell*            cell    = [tableView dequeueReusableCellWithIdentifier:CELL forIndexPath:indexPath];
  UIListContentConfiguration* content = [UIListContentConfiguration subtitleCellConfiguration];
  cell.selectionStyle                 = UITableViewCellSelectionStyleDefault;
  if ([self isScratch:indexPath]) {
    [self showScratchIn:content];
  }
  else {
    [self show:(int) indexPath.row of:*[self offeredIn:indexPath.section] in:content cell:cell];
  }
  cell.contentConfiguration = content;
  cell.accessoryView        = [self isOfTheUser:indexPath.section] ? [self moreButtonOfSnapshotAt:(int) indexPath.row] : nil;
  return cell;
}

- (UIButton*)moreButtonOfSnapshotAt:(int)index {
  UIButton* more = [UIButton buttonWithType:UIButtonTypeSystem];
  [more setImage:[UIImage systemImageNamed:MORE] forState:UIControlStateNormal];
  more.frame                    = CGRectMake(0, 0, MORE_SIDE, MORE_SIDE);
  more.tintColor                = LobbyPalette.accent;
  more.accessibilityLabel       = [CARE_OF stringByAppendingString:textOf(_saved->snapshot(index).label())];
  more.menu                     = [self menuOfSnapshotAt:index from:more];
  more.showsMenuAsPrimaryAction = YES;
  return more;
}

- (UIMenu*)menuOfSnapshotAt:(int)index from:(UIView*)view {
  __weak StartChoiceViewController* const weakSelf = self;
  __weak UIView* const                    weakView = view;
  UIAction* share = [UIAction actionWithTitle:EXPORT image:[UIImage systemImageNamed:SHARE] identifier:nil handler:^(UIAction* action) {
    [weakSelf exportSnapshotAt:index from:weakView];
  }];
  UIAction* remove = [UIAction actionWithTitle:DELETE image:[UIImage systemImageNamed:TRASH] identifier:nil handler:^(UIAction* action) {
    [weakSelf deleteSnapshotAt:index];
  }];
  remove.attributes = UIMenuElementAttributesDestructive;
  return [UIMenu menuWithChildren:@[ share, remove ]];
}

- (void)showScratchIn:(UIListContentConfiguration*)content {
  content.text                                         = textOf(StartText::fromScratch());
  content.textProperties.font                          = [UIFont preferredFontForTextStyle:UIFontTextStyleHeadline];
  content.textProperties.color                         = LobbyPalette.accent;
  content.secondaryText                                = textOf(StartText::aboutScratch());
  content.secondaryTextProperties.color                = LobbyPalette.secondaryText;
  content.image                                        = [UIImage systemImageNamed:POWER];
  content.imageProperties.tintColor                    = LobbyPalette.accent;
  content.imageProperties.preferredSymbolConfiguration = [UIImageSymbolConfiguration configurationWithPointSize:ICON_POINTS];
}

- (void)show:(int)index of:(const OfferedSnapshots&)offered in:(UIListContentConfiguration*)content cell:(UITableViewCell*)cell {
  const bool refused                    = offered.isRefused(index);
  content.text                          = textOf(offered.snapshot(index).label());
  content.textProperties.color          = refused ? LobbyPalette.muted : LobbyPalette.text;
  content.secondaryTextProperties.color = LobbyPalette.secondaryText;
  content.secondaryAttributedText       = [self detailsOf:index of:offered font:content.secondaryTextProperties.font];
  cell.selectionStyle                   = refused ? UITableViewCellSelectionStyleNone : UITableViewCellSelectionStyleDefault;
}

- (NSAttributedString*)detailsOf:(int)index of:(const OfferedSnapshots&)offered font:(UIFont*)font {
  NSMutableAttributedString* details = [self helpOf:offered.snapshot(index) font:font];
  [self endTheLineOf:details];
  [details appendAttributedString:[[NSAttributedString alloc] initWithString:_notes[textOf(offered.file(index))] ?: @""]];
  [self endTheLineOf:details];
  if (offered.isRefused(index)) {
    [details appendAttributedString:[[NSAttributedString alloc] initWithString:[NOT_OPENED stringByAppendingString:textOf(offered.refusal(index))]
                                                                    attributes:@{ NSForegroundColorAttributeName : LobbyPalette.danger }]];
  }
  else {
    [details appendAttributedString:[self screensOf:offered.file(index)]];
  }
  return details;
}

- (void)endTheLineOf:(NSMutableAttributedString*)details {
  if (details.length > 0 && ![details.string hasSuffix:LINE]) {
    [details appendAttributedString:[[NSAttributedString alloc] initWithString:LINE]];
  }
}

- (NSAttributedString*)screensOf:(const std::string&)file {
  NSArray<UIImage*>* const         images = _screens[textOf(file)];
  NSMutableAttributedString* const line   = [[NSMutableAttributedString alloc] init];
  const int                        altos  = images == nil ? _room->size() : (int) images.count;
  for (int machine = 0; machine < altos; machine++) {
    NSTextAttachment* const screen = [NSTextAttachment textAttachmentWithImage:images == nil ? SnapshotScreenImages::blank() : images[(NSUInteger) machine]];
    screen.accessibilityLabel      = [SCREEN_OF stringByAppendingString:[self labelOf:machine]];
    [line appendAttributedString:[NSAttributedString attributedStringWithAttachment:screen]];
    [line appendAttributedString:[[NSAttributedString alloc] initWithString:SPACE]];
  }
  return line;
}

- (NSString*)labelOf:(int)machine {
  return machine < _room->size() ? textOf(_room->machine(machine).label()) : [ALTO stringByAppendingFormat:@"%d", machine + 1];
}

- (NSMutableAttributedString*)helpOf:(const NamedSnapshot&)snapshot font:(UIFont*)font {
  NSDictionary*              code = @{ NSFontAttributeName : [UIFont monospacedSystemFontOfSize:font.pointSize weight:UIFontWeightRegular] };
  NSMutableAttributedString* help = [[NSMutableAttributedString alloc] init];
  for (const MarkedRun& run : MarkedText::runsOf(snapshot.help())) {
    [help appendAttributedString:[[NSAttributedString alloc] initWithString:textOf(run.text()) attributes:run.isCode() ? code : @{}]];
  }
  return help;
}

- (void)tableView:(UITableView*)tableView didSelectRowAtIndexPath:(NSIndexPath*)indexPath {
  [tableView deselectRowAtIndexPath:indexPath animated:YES];
  if ([self isScratch:indexPath]) {
    [_delegate startChoiceDidChooseScratch:self];
  }
  else if (![self offeredIn:indexPath.section]->isRefused((int) indexPath.row)) {
    [self open:(int) indexPath.row of:[self offeredIn:indexPath.section]];
  }
}

- (void)open:(int)index of:(OfferedSnapshots*)offered {
  const std::unique_ptr<RoomSnapshot> opened = offered->open(index);
  if (opened == nullptr) {
    LogSink_iOS().write(LogText::snapshotRefused(offered->snapshot(index).label(), offered->refusal(index)));
    [self.tableView reloadData];
    return;
  }
  [_delegate startChoice:self didOpen:*opened of:offered->snapshot(index)];
}

- (void)deleteSnapshotAt:(int)index {
  try {
    _user->remove(_saved->snapshot(index));
  }
  catch (const std::exception& gone) {
    LogSink_iOS().write(LogText::of(std::string("snapshot not deleted: ") + gone.what()));
  }
  [self listTheUsers];
  [self.tableView reloadData];
}

- (NSURL*)fileOfSnapshotAt:(int)index {
  return [NSURL fileURLWithPath:textOf(_saved->file(index))];
}

- (void)exportSnapshotAt:(int)index from:(UIView*)view {
  UIActivityViewController* share = [[UIActivityViewController alloc] initWithActivityItems:@[ [self fileOfSnapshotAt:index] ] applicationActivities:nil];
  share.popoverPresentationController.sourceView = self.view;
  share.popoverPresentationController.sourceRect = [view convertRect:view.bounds toView:self.view];
  [self presentViewController:share animated:YES completion:nil];
}

@end
