#import "RunListViewController.h"

#import "CreditsViewController.h"
#import "DesktopDither.h"
#import "RunBackground.h"

#include "ResourceFiles.hpp"
#include "Run.hpp"
#include "RunCatalogue.hpp"
#include "RunSelection.hpp"
#include "RunText.hpp"
#include "room/RoomCatalogue.hpp"
#include "room/RoomText.hpp"

#include <memory>
#include <vector>

static NSString* const CELL                   = @"Run";
static NSString* const ROOM_CELL              = @"Room";
static NSString* const TOGGLE_CELL            = @"Toggle";
static NSString* const SECTION_HEADER         = @"Section";
static NSString* const TITLE                  = @"Interim";
static NSString* const ROOMS                  = @"Rooms";
static NSString* const RUNS                   = @"Runs";
static NSString* const ROOMS_HELP             = @"Spaces with several Altos";
static NSString* const RUNS_HELP              = @"One Alto";
static NSString* const CREDITS                = @"Credits";
static NSString* const TITLE_ICON             = @"TitleIcon";
static NSString* const NO_SCREENSHOT          = @"No screenshot";
static NSString* const OK                     = @"OK";
static NSString* const LINE                   = @"\n";
static const CGSize    THUMBNAIL_SIZE         = {160, 120};
static const CGSize    COMPACT_THUMBNAIL_SIZE = {96, 72};

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation RunListViewController {
  const RunCatalogue*           _catalogue;
  const RoomCatalogue*          _rooms;
  std::unique_ptr<RunSelection> _selection;
  std::string                   _restricted;
  const ResourceFiles*          _files;
  __weak id<RunListDelegate>    _delegate;
  UIImage*                      _noScreenshot;
}

- (instancetype)initWithCatalogue:(const RunCatalogue*)catalogue
                            rooms:(const RoomCatalogue*)rooms
                       restricted:(const std::string&)restricted
                            files:(const ResourceFiles*)files
                         delegate:(id<RunListDelegate>)delegate {
  self = [super initWithStyle:UITableViewStyleInsetGrouped];
  if (self) {
    _catalogue  = catalogue;
    _rooms      = rooms;
    _selection  = std::make_unique<RunSelection>(catalogue);
    _restricted = restricted;
    _files      = files;
    _delegate   = delegate;
    self.title  = TITLE;
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  [self.tableView registerClass:UITableViewCell.class forCellReuseIdentifier:CELL];
  [self.tableView registerClass:UITableViewCell.class forCellReuseIdentifier:ROOM_CELL];
  [self.tableView registerClass:UITableViewCell.class forCellReuseIdentifier:TOGGLE_CELL];
  [self.tableView registerClass:UITableViewHeaderFooterView.class forHeaderFooterViewReuseIdentifier:SECTION_HEADER];
  UINavigationBarAppearance* bar = [[UINavigationBarAppearance alloc] init];
  [bar configureWithOpaqueBackground];
  self.navigationItem.scrollEdgeAppearance = bar;
  self.navigationItem.leftBarButtonItem    = [self titleIcon];
  self.navigationItem.rightBarButtonItem   = [[UIBarButtonItem alloc] initWithTitle:CREDITS style:UIBarButtonItemStylePlain target:self action:@selector(showCredits)];
}

- (void)showCredits {
  CreditsViewController* credits = [[CreditsViewController alloc] initWithLinkOpener:^(NSURL* link) {
    [UIApplication.sharedApplication openURL:link options:@{} completionHandler:nil];
  }];
  [self.navigationController pushViewController:credits animated:YES];
}

- (UIBarButtonItem*)titleIcon {
  UIImageView*     icon = [[UIImageView alloc] initWithImage:[UIImage imageNamed:TITLE_ICON]];
  UIBarButtonItem* item = [[UIBarButtonItem alloc] initWithCustomView:icon];
  if (@available(iOS 26.0, *)) {
    item.hidesSharedBackground = YES;
  }
  return item;
}

- (void)viewIsAppearing:(BOOL)animated {
  [super viewIsAppearing:animated];
  self.tableView.backgroundColor = [DesktopDither colorAtScale:self.traitCollection.displayScale];
}

- (bool)hasRooms {
  return _rooms->size() > 0;
}

- (bool)isRoomSection:(NSInteger)section {
  return [self hasRooms] && section == 0;
}

- (NSInteger)numberOfSectionsInTableView:(UITableView*)tableView {
  return [self hasRooms] ? 2 : 1;
}

- (NSString*)tableView:(UITableView*)tableView titleForHeaderInSection:(NSInteger)section {
  if (![self hasRooms]) {
    return nil;
  }
  return [self isRoomSection:section] ? ROOMS : RUNS;
}

- (UIView*)tableView:(UITableView*)tableView viewForHeaderInSection:(NSInteger)section {
  if (![self hasRooms]) {
    return nil;
  }
  UITableViewHeaderFooterView* header  = [tableView dequeueReusableHeaderFooterViewWithIdentifier:SECTION_HEADER];
  UIListContentConfiguration*  content = [UIListContentConfiguration groupedHeaderConfiguration];
  content.text                                  = [self tableView:tableView titleForHeaderInSection:section];
  content.secondaryText                         = [self isRoomSection:section] ? ROOMS_HELP : RUNS_HELP;
  content.prefersSideBySideTextAndSecondaryText = YES;
  header.contentConfiguration                   = content;
  return header;
}

- (NSInteger)tableView:(UITableView*)tableView numberOfRowsInSection:(NSInteger)section {
  if ([self isRoomSection:section]) {
    return _rooms->size();
  }
  return _selection->size() + (_selection->canToggle() ? 1 : 0);
}

- (bool)isToggleRow:(NSIndexPath*)indexPath {
  return ![self isRoomSection:indexPath.section] && indexPath.row == _selection->size();
}

- (UITableViewCell*)tableView:(UITableView*)tableView cellForRowAtIndexPath:(NSIndexPath*)indexPath {
  if ([self isRoomSection:indexPath.section]) {
    return [self roomCellIn:tableView of:_rooms->room((int) indexPath.row)];
  }
  return [self isToggleRow:indexPath] ? [self toggleCellIn:tableView] : [self runCellIn:tableView of:_selection->run((int) indexPath.row)];
}

- (UITableViewCell*)roomCellIn:(UITableView*)tableView of:(const Room&)room {
  const bool                  available = room.isAvailableIn(_restricted, _files);
  UITableViewCell*            cell      = [tableView dequeueReusableCellWithIdentifier:ROOM_CELL];
  UIListContentConfiguration* content   = [UIListContentConfiguration subtitleCellConfiguration];
  content.text                               = textOf(room.name());
  content.secondaryText                      = [self lines:room.description() details:RoomText::details(room) missing:room.missingPacksIn(_restricted, _files)];
  content.image                              = [self thumbnailOfRoom:room];
  content.imageProperties.maximumSize        = [self thumbnailSize];
  content.imageProperties.reservedLayoutSize = [self thumbnailSize];
  content.textProperties.color               = available ? UIColor.labelColor : UIColor.secondaryLabelColor;
  cell.contentConfiguration                  = content;
  cell.backgroundConfiguration               = [RunBackground rowConfigurationOf:room.machine(0).run()];
  cell.overrideUserInterfaceStyle            = [RunBackground rowStyleOf:room.machine(0).run()];
  cell.selectionStyle                        = available ? UITableViewCellSelectionStyleDefault : UITableViewCellSelectionStyleNone;
  cell.accessoryType                         = available ? UITableViewCellAccessoryDisclosureIndicator : UITableViewCellAccessoryNone;
  return cell;
}

- (UITableViewCell*)toggleCellIn:(UITableView*)tableView {
  UITableViewCell*            cell    = [tableView dequeueReusableCellWithIdentifier:TOGGLE_CELL];
  UIListContentConfiguration* content = [UIListContentConfiguration cellConfiguration];
  content.text                     = textOf(_selection->toggleTitle());
  content.textProperties.color     = UIColor.tintColor;
  content.textProperties.alignment = UIListContentTextAlignmentCenter;
  cell.contentConfiguration        = content;
  return cell;
}

- (UITableViewCell*)runCellIn:(UITableView*)tableView of:(const Run&)run {
  const bool                  available = run.isAvailableIn(_restricted, _files);
  UITableViewCell*            cell      = [tableView dequeueReusableCellWithIdentifier:CELL];
  UIListContentConfiguration* content   = [UIListContentConfiguration subtitleCellConfiguration];
  content.text                               = textOf(run.name());
  content.secondaryText                      = [self detailsOf:run missing:run.missingPacksIn(_restricted, _files)];
  content.image                              = [self thumbnailOf:run];
  content.imageProperties.maximumSize        = [self thumbnailSize];
  content.imageProperties.reservedLayoutSize = [self thumbnailSize];
  content.textProperties.color               = available ? UIColor.labelColor : UIColor.secondaryLabelColor;
  cell.contentConfiguration                  = content;
  cell.backgroundConfiguration               = [RunBackground rowConfigurationOf:run];
  cell.overrideUserInterfaceStyle            = [RunBackground rowStyleOf:run];
  cell.selectionStyle                        = available ? UITableViewCellSelectionStyleDefault : UITableViewCellSelectionStyleNone;
  cell.accessoryType                         = available ? UITableViewCellAccessoryDisclosureIndicator : UITableViewCellAccessoryNone;
  return cell;
}

- (CGSize)thumbnailSize {
  return self.traitCollection.horizontalSizeClass == UIUserInterfaceSizeClassCompact ? COMPACT_THUMBNAIL_SIZE : THUMBNAIL_SIZE;
}

- (NSString*)detailsOf:(const Run&)run missing:(const std::vector<std::string>&)missing {
  return [self lines:run.description() details:RunText::details(run) missing:missing];
}

- (NSString*)lines:(const std::string&)description details:(const std::string&)details missing:(const std::vector<std::string>&)missing {
  NSMutableArray<NSString*>* lines = [NSMutableArray array];
  if (!description.empty()) {
    [lines addObject:textOf(description)];
  }
  [lines addObject:textOf(details)];
  if (!missing.empty()) {
    [lines addObject:textOf(RunText::notInTheApp(missing))];
  }
  return [lines componentsJoinedByString:LINE];
}

- (UIImage*)thumbnailOf:(const Run&)run {
  return [self thumbnailAt:run.screenshotIn(_restricted) saved:run.hasScreenshotIn(_restricted, _files)];
}

- (UIImage*)thumbnailOfRoom:(const Room&)room {
  return [self thumbnailAt:room.screenshotIn(_restricted) saved:room.hasScreenshotIn(_restricted, _files)];
}

- (UIImage*)thumbnailAt:(const std::string&)path saved:(bool)saved {
  UIImage* screenshot = saved ? [UIImage imageWithContentsOfFile:textOf(path)] : nil;
  return screenshot != nil ? screenshot : [self noScreenshot];
}

- (UIImage*)noScreenshot {
  if (_noScreenshot == nil) {
    _noScreenshot = [[[UIGraphicsImageRenderer alloc] initWithSize:THUMBNAIL_SIZE] imageWithActions:^(UIGraphicsImageRendererContext* context) {
      NSDictionary* attributes = @{
        NSFontAttributeName : [UIFont preferredFontForTextStyle:UIFontTextStyleCaption1],
        NSForegroundColorAttributeName : UIColor.secondaryLabelColor,
      };
      const CGSize textSize = [NO_SCREENSHOT sizeWithAttributes:attributes];
      [UIColor.tertiarySystemFillColor setFill];
      [context fillRect:CGRectMake(0, 0, THUMBNAIL_SIZE.width, THUMBNAIL_SIZE.height)];
      [NO_SCREENSHOT drawAtPoint:CGPointMake((THUMBNAIL_SIZE.width - textSize.width) / 2, (THUMBNAIL_SIZE.height - textSize.height) / 2) withAttributes:attributes];
    }];
  }
  return _noScreenshot;
}

- (std::vector<std::string>)missingPacksOfRow:(NSIndexPath*)indexPath {
  if ([self isRoomSection:indexPath.section]) {
    return _rooms->room((int) indexPath.row).missingPacksIn(_restricted, _files);
  }
  if ([self isToggleRow:indexPath]) {
    return {};
  }
  return _selection->run((int) indexPath.row).missingPacksIn(_restricted, _files);
}

- (NSString*)nameOfRow:(NSIndexPath*)indexPath {
  return textOf([self isRoomSection:indexPath.section] ? _rooms->room((int) indexPath.row).name() : _selection->run((int) indexPath.row).name());
}

- (void)explain:(const std::vector<std::string>&)missing ofRow:(NSIndexPath*)indexPath {
  UIAlertController* alert = [UIAlertController alertControllerWithTitle:[self nameOfRow:indexPath] message:textOf(RunText::missingPacks(missing)) preferredStyle:UIAlertControllerStyleAlert];
  [alert addAction:[UIAlertAction actionWithTitle:OK style:UIAlertActionStyleDefault handler:nil]];
  [self presentViewController:alert animated:YES completion:nil];
}

- (void)tableView:(UITableView*)tableView didSelectRowAtIndexPath:(NSIndexPath*)indexPath {
  const std::vector<std::string> missing = [self missingPacksOfRow:indexPath];
  if (!missing.empty()) {
    [tableView deselectRowAtIndexPath:indexPath animated:YES];
    [self explain:missing ofRow:indexPath];
  }
  else if ([self isRoomSection:indexPath.section]) {
    [_delegate runList:self didChooseRoomAt:(int) indexPath.row];
  }
  else if ([self isToggleRow:indexPath]) {
    _selection->toggle();
    [tableView reloadData];
  }
  else {
    [_delegate runList:self didChooseRunAt:_selection->catalogueIndex((int) indexPath.row)];
  }
}

- (NSString*)tableView:(UITableView*)tableView titleForFooterInSection:(NSInteger)section {
  const std::vector<std::string>& problems = [self isRoomSection:section] ? _rooms->problems() : _catalogue->problems();
  if (problems.empty()) {
    return nil;
  }
  NSMutableArray<NSString*>* lines = [NSMutableArray array];
  for (const std::string& problem : problems) {
    [lines addObject:textOf(problem)];
  }
  return [lines componentsJoinedByString:LINE];
}

@end
