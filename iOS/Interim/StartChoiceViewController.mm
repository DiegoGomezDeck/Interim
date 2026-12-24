#import "StartChoiceViewController.h"

#import "SnapshotScreenImages.hpp"

#import <dispatch/dispatch.h>

#include "ResourceFiles.hpp"
#include "Room.hpp"
#include "panels/MarkedText.hpp"
#include "snapshots/OfferedSnapshots.hpp"
#include "snapshots/OriginalPacks.hpp"
#include "snapshots/UserSnapshots.hpp"

#include <exception>
#include <memory>

static NSString* const CELL         = @"Start";
static NSString* const QUESTION     = @"Choose where to start";
static NSString* const FROM_SCRATCH = @"Start from scratch";
static NSString* const YOURS        = @"Your snapshots";
static NSString* const HOW_TO_CARE  = @"Swipe one to the left to export or delete it.";
static NSString* const EXPORT       = @"Export";
static NSString* const DELETE       = @"Delete";
static NSString* const NOT_OPENED   = @"Not opened: ";
static NSString* const SCREEN_OF    = @"Screen of ";
static NSString* const ALTO         = @"Alto ";
static NSString* const LINE         = @"\n";
static NSString* const SPACE        = @" ";
static const char* const QUEUE      = "Interim.snapshotScreens";
static const NSInteger SCRATCH_ROW  = 0;
static const NSInteger USER_SECTION = 1;

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation StartChoiceViewController {
  std::unique_ptr<const Room>          _room;
  std::unique_ptr<const UserSnapshots> _user;
  const ResourceFiles*                 _files;
  std::unique_ptr<const OriginalPacks> _packs;
  std::unique_ptr<OfferedSnapshots>    _named;
  std::unique_ptr<OfferedSnapshots>    _saved;
  __weak id<StartChoiceDelegate>       _delegate;
  dispatch_queue_t                     _reading;
  NSMutableDictionary<NSString*, NSArray<UIImage*>*>* _screens;
  NSMutableDictionary<NSString*, NSString*>*          _notes;
}

- (instancetype)initWithRoom:(const Room&)room
                  restricted:(const std::string&)restricted
                        user:(const UserSnapshots&)user
                       files:(const ResourceFiles*)files
                    delegate:(id<StartChoiceDelegate>)delegate {
  self = [super initWithStyle:UITableViewStyleInsetGrouped];
  if (self) {
    _room      = std::make_unique<const Room>(room);
    _user      = std::make_unique<const UserSnapshots>(user);
    _files     = files;
    _packs     = std::make_unique<const OriginalPacks>(restricted);
    _named     = std::make_unique<OfferedSnapshots>(room, restricted, *_packs, files);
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
    NSLog(@"%s: %s", file.c_str(), refused.what());
  }
}

- (void)showScreens:(NSArray<UIImage*>*)screens notes:(NSString*)notes ofFile:(NSString*)file {
  _screens[file] = screens;
  _notes[file]   = notes;
  [self.tableView reconfigureRowsAtIndexPaths:self.tableView.indexPathsForVisibleRows ?: @[]];
}

- (void)listTheUsers {
  _saved = std::make_unique<OfferedSnapshots>(_room->withSnapshots(_user->all()), _user->folder(), *_packs, _files);
}

- (NSInteger)numberOfSectionsInTableView:(UITableView*)tableView {
  return _saved->size() > 0 ? 2 : 1;
}

- (NSString*)tableView:(UITableView*)tableView titleForHeaderInSection:(NSInteger)section {
  return section == USER_SECTION ? YOURS : QUESTION;
}

- (NSString*)tableView:(UITableView*)tableView titleForFooterInSection:(NSInteger)section {
  return section == USER_SECTION ? HOW_TO_CARE : nil;
}

- (NSInteger)tableView:(UITableView*)tableView numberOfRowsInSection:(NSInteger)section {
  return section == USER_SECTION ? _saved->size() : 1 + _named->size();
}

- (bool)isScratch:(NSIndexPath*)indexPath {
  return indexPath.section != USER_SECTION && indexPath.row == SCRATCH_ROW;
}

- (OfferedSnapshots*)offeredAt:(NSIndexPath*)indexPath {
  return indexPath.section == USER_SECTION ? _saved.get() : _named.get();
}

- (int)snapshotAt:(NSIndexPath*)indexPath {
  return (int) (indexPath.section == USER_SECTION ? indexPath.row : indexPath.row - 1);
}

- (UITableViewCell*)tableView:(UITableView*)tableView cellForRowAtIndexPath:(NSIndexPath*)indexPath {
  UITableViewCell*            cell    = [tableView dequeueReusableCellWithIdentifier:CELL forIndexPath:indexPath];
  UIListContentConfiguration* content = [UIListContentConfiguration subtitleCellConfiguration];
  cell.selectionStyle                 = UITableViewCellSelectionStyleDefault;
  content.text                        = FROM_SCRATCH;
  if (![self isScratch:indexPath]) {
    [self show:[self snapshotAt:indexPath] of:*[self offeredAt:indexPath] in:content cell:cell];
  }
  cell.contentConfiguration = content;
  return cell;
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
  else if (![self offeredAt:indexPath]->isRefused([self snapshotAt:indexPath])) {
    [self open:[self snapshotAt:indexPath] of:[self offeredAt:indexPath]];
  }
}

- (void)open:(int)index of:(OfferedSnapshots*)offered {
  const std::unique_ptr<RoomSnapshot> opened = offered->open(index);
  if (opened == nullptr) {
    [self.tableView reloadData];
    return;
  }
  [_delegate startChoice:self didOpen:*opened of:offered->snapshot(index)];
}

- (UISwipeActionsConfiguration*)tableView:(UITableView*)tableView trailingSwipeActionsConfigurationForRowAtIndexPath:(NSIndexPath*)indexPath {
  if (indexPath.section != USER_SECTION) {
    return [UISwipeActionsConfiguration configurationWithActions:@[]];
  }
  const int                               index    = [self snapshotAt:indexPath];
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
    NSLog(@"%s", gone.what());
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
