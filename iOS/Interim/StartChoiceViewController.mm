#import "StartChoiceViewController.h"

#import "LogSink_iOS.hpp"
#import "SnapshotScreenImages.hpp"

#import <dispatch/dispatch.h>

#include "ResourceFiles.hpp"
#include "Room.hpp"
#include "files/PROMImageFiles.hpp"
#include "log/LogText.hpp"
#include "panels/MarkedText.hpp"
#include "snapshots/OfferedSnapshots.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/UserSnapshots.hpp"

#include <exception>
#include <memory>
#include <string>

static NSString* const   CELL            = @"Start";
static NSString* const   QUESTION        = @"Choose where to start";
static NSString* const   FROM_SCRATCH    = @"Start from scratch";
static NSString* const   ABOUT_SCRATCH   = @"Every Alto starts from its disks, and you type the commands of the help.";
static NSString* const   POWER           = @"power";
static NSString* const   PREPARED        = @"Or start from a snapshot";
static NSString* const   YOURS           = @"Your snapshots";
static NSString* const   HOW_TO_CARE     = @"Swipe one to the left to export or delete it.";
static NSString* const   EXPORT          = @"Export";
static NSString* const   DELETE          = @"Delete";
static NSString* const   NOT_OPENED      = @"Not opened: ";
static NSString* const   SCREEN_OF       = @"Screen of ";
static NSString* const   ALTO            = @"Alto ";
static NSString* const   LINE            = @"\n";
static NSString* const   SPACE           = @" ";
static const char* const QUEUE           = "Interim.snapshotScreens";
static const NSInteger   SCRATCH_SECTION = 0;
static const NSInteger   NAMED_SECTION   = 1;
static const CGFloat     ICON_POINTS     = 28;

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation StartChoiceViewController {
  std::unique_ptr<const Room>          _room;
  std::unique_ptr<const UserSnapshots> _user;
  const ResourceFiles*                 _files;
  std::unique_ptr<const OriginalPacks> _packs;
  std::unique_ptr<const PROMImages>    _proms;
  std::unique_ptr<OfferedSnapshots>    _named;
  std::unique_ptr<OfferedSnapshots>    _saved;
  __weak id<StartChoiceDelegate>       _delegate;
  dispatch_queue_t                     _reading;
  NSMutableDictionary<NSString*, NSArray<UIImage*>*>* _screens;
  NSMutableDictionary<NSString*, NSString*>*          _notes;
}

- (instancetype)initWithRoom:(const Room&)room
                  restricted:(const std::string&)restricted
                  promFolder:(const std::string&)promFolder
                        user:(const UserSnapshots&)user
                       files:(const ResourceFiles*)files
                    delegate:(id<StartChoiceDelegate>)delegate {
  self = [super initWithStyle:UITableViewStyleInsetGrouped];
  if (self) {
    _room      = std::make_unique<const Room>(room);
    _user      = std::make_unique<const UserSnapshots>(user);
    _files     = files;
    _packs     = std::make_unique<const OriginalPacks>(restricted);
    _proms     = std::make_unique<const PROMImageFiles>(promFolder);
    _named     = std::make_unique<OfferedSnapshots>(room, restricted, *_packs, _proms.get(), files);
    _delegate  = delegate;
    _reading   = dispatch_queue_create(QUEUE, dispatch_queue_attr_make_with_qos_class(DISPATCH_QUEUE_SERIAL, QOS_CLASS_USER_INITIATED, 0));
    _screens   = [NSMutableDictionary dictionary];
    _notes     = [NSMutableDictionary dictionary];
    [self listTheUsers];
    self.title = textOf(room.name());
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

- (void)listTheUsers {
  _saved = std::make_unique<OfferedSnapshots>(_room->withSnapshots(_user->all()), _user->folder(), *_packs, _proms.get(), _files);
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
  return [self isOfTheUser:section] ? YOURS : PREPARED;
}

- (NSString*)tableView:(UITableView*)tableView titleForFooterInSection:(NSInteger)section {
  return [self isOfTheUser:section] ? HOW_TO_CARE : nil;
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
  return cell;
}

- (void)showScratchIn:(UIListContentConfiguration*)content {
  content.text                                         = FROM_SCRATCH;
  content.textProperties.font                          = [UIFont preferredFontForTextStyle:UIFontTextStyleHeadline];
  content.textProperties.color                         = self.view.tintColor;
  content.secondaryText                                = ABOUT_SCRATCH;
  content.image                                        = [UIImage systemImageNamed:POWER];
  content.imageProperties.tintColor                    = self.view.tintColor;
  content.imageProperties.preferredSymbolConfiguration = [UIImageSymbolConfiguration configurationWithPointSize:ICON_POINTS];
}

- (void)show:(int)index of:(const OfferedSnapshots&)offered in:(UIListContentConfiguration*)content cell:(UITableViewCell*)cell {
  const bool refused              = offered.isRefused(index);
  content.text                    = textOf(offered.snapshot(index).label());
  content.textProperties.color    = refused ? UIColor.tertiaryLabelColor : UIColor.labelColor;
  content.secondaryAttributedText = [self detailsOf:index of:offered font:content.secondaryTextProperties.font];
  cell.selectionStyle             = refused ? UITableViewCellSelectionStyleNone : UITableViewCellSelectionStyleDefault;
}

- (NSAttributedString*)detailsOf:(int)index of:(const OfferedSnapshots&)offered font:(UIFont*)font {
  NSMutableAttributedString* details = [self helpOf:offered.snapshot(index) font:font];
  [self endTheLineOf:details];
  [details appendAttributedString:[[NSAttributedString alloc] initWithString:_notes[textOf(offered.file(index))] ?: @""]];
  [self endTheLineOf:details];
  if (offered.isRefused(index)) {
    [details appendAttributedString:[[NSAttributedString alloc] initWithString:[NOT_OPENED stringByAppendingString:textOf(offered.refusal(index))]
                                                                    attributes:@{ NSForegroundColorAttributeName : UIColor.systemRedColor }]];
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

- (UISwipeActionsConfiguration*)tableView:(UITableView*)tableView trailingSwipeActionsConfigurationForRowAtIndexPath:(NSIndexPath*)indexPath {
  if (![self isOfTheUser:indexPath.section]) {
    return [UISwipeActionsConfiguration configurationWithActions:@[]];
  }
  const int                               index    = (int) indexPath.row;
  __weak StartChoiceViewController* const weakSelf = self;
  UIContextualAction* remove = [UIContextualAction contextualActionWithStyle:UIContextualActionStyleDestructive title:DELETE handler:^(UIContextualAction* action, UIView* view, void (^done)(BOOL)) {
    done(YES);
    [weakSelf deleteSnapshotAt:index];
  }];
  UIContextualAction* share = [UIContextualAction contextualActionWithStyle:UIContextualActionStyleNormal title:EXPORT handler:^(UIContextualAction* action, UIView* view, void (^done)(BOOL)) {
    done(YES);
    [weakSelf exportSnapshotAt:index from:view];
  }];
  UISwipeActionsConfiguration* actions = [UISwipeActionsConfiguration configurationWithActions:@[ remove, share ]];
  actions.performsFirstActionWithFullSwipe = NO;
  return actions;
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
