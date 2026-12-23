#import "RunListViewController.h"

#import "CreditsViewController.h"
#import "DesktopDither.h"
#import "LobbyIconImages.h"
#import "RunBackground.h"

#include "ResourceFiles.hpp"
#include "Room.hpp"
#include "Run.hpp"
#include "RunCatalogue.hpp"
#include "RunSelection.hpp"
#include "RunText.hpp"
#include "room/LobbyIcons.hpp"
#include "room/RoomCatalogue.hpp"
#include "room/RoomText.hpp"

#include <memory>
#include <vector>

static NSString* const CELL                   = @"Run";
static NSString* const TOGGLE_CELL            = @"Toggle";
static NSString* const SECTION_HEADER         = @"Section";
static NSString* const TITLE                  = @"Interim Alto Lobby";
static NSString* const ROOMS                  = @"Rooms";
static NSString* const RUNS                   = @"Runs";
static NSString* const ROOMS_HELP             = @"Spaces with several Altos connected over Ethernet";
static NSString* const RUNS_HELP              = @"One Alto";
static NSString* const CREDITS                = @"Credits";
static NSString* const HELP                   = @"Help";
static NSString* const ABOUT                  = @"A museum you can use";
static NSString* const ABOUT_HELP             = @"What the Xerox Alto was, who made it and what grew up on it";
static NSString* const ABOUT_ICON             = @"chevron.forward";
static NSString* const TITLE_ICON             = @"TitleIcon";
static NSString* const NO_SCREENSHOT          = @"No screenshot";
static NSString* const OK                     = @"OK";
static NSString* const LINE                   = @"\n";
static NSString* const SEPARATOR              = @" · ";
static const CGFloat   ABOUT_PADDING          = 12;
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
  [self.tableView registerClass:UITableViewCell.class forCellReuseIdentifier:TOGGLE_CELL];
  [self.tableView registerClass:UITableViewHeaderFooterView.class forHeaderFooterViewReuseIdentifier:SECTION_HEADER];
  UINavigationBarAppearance* bar = [[UINavigationBarAppearance alloc] init];
  [bar configureWithOpaqueBackground];
  self.navigationItem.scrollEdgeAppearance = bar;
  self.navigationItem.leftBarButtonItem    = [self titleIcon];
  self.navigationItem.rightBarButtonItems  = @[
    [[UIBarButtonItem alloc] initWithTitle:CREDITS style:UIBarButtonItemStylePlain target:self action:@selector(showCredits)],
    [[UIBarButtonItem alloc] initWithTitle:HELP style:UIBarButtonItemStylePlain target:self action:@selector(askForHelp)]
  ];
  self.tableView.tableHeaderView = [self headerWith:[self aboutButton]];
}

- (UIButton*)aboutButton {
  UIButtonConfiguration* configuration = [UIButtonConfiguration grayButtonConfiguration];
  configuration.title                      = ABOUT;
  configuration.subtitle                   = ABOUT_HELP;
  configuration.titleAlignment             = UIButtonConfigurationTitleAlignmentLeading;
  configuration.image                      = [UIImage systemImageNamed:ABOUT_ICON];
  configuration.imagePlacement             = NSDirectionalRectEdgeTrailing;
  configuration.imagePadding               = ABOUT_PADDING;
  configuration.background.backgroundColor = UIColor.secondarySystemGroupedBackgroundColor;
  UIButton* button = [UIButton buttonWithConfiguration:configuration primaryAction:nil];
  [button addTarget:self action:@selector(askForAbout) forControlEvents:UIControlEventTouchUpInside];
  return button;
}

- (UIView*)headerWith:(UIButton*)button {
  UIView* header = [[UIView alloc] init];
  button.translatesAutoresizingMaskIntoConstraints = NO;
  [header addSubview:button];
  [NSLayoutConstraint activateConstraints:@[
    [button.leadingAnchor constraintEqualToAnchor:header.layoutMarginsGuide.leadingAnchor],
    [button.trailingAnchor constraintEqualToAnchor:header.layoutMarginsGuide.trailingAnchor],
    [button.topAnchor constraintEqualToAnchor:header.topAnchor constant:ABOUT_PADDING],
    [button.bottomAnchor constraintEqualToAnchor:header.bottomAnchor constant:-ABOUT_PADDING]
  ]];
  return header;
}

- (void)viewDidLayoutSubviews {
  [super viewDidLayoutSubviews];
  UIView*       header = self.tableView.tableHeaderView;
  const CGFloat width  = self.tableView.bounds.size.width;
  const CGFloat height = [header systemLayoutSizeFittingSize:CGSizeMake(width, 0) withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel].height;
  if (header.frame.size.height != height) {
    header.frame                   = CGRectMake(0, 0, width, height);
    self.tableView.tableHeaderView = header;
  }
}

- (void)askForAbout {
  [_delegate runListDidAskForAbout:self];
}

- (void)askForHelp {
  [_delegate runListDidAskForHelp:self];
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

- (Room)roomOfRow:(NSIndexPath*)indexPath {
  return [self isRoomSection:indexPath.section] ? _rooms->room((int) indexPath.row) : Room(_selection->run((int) indexPath.row));
}

- (std::vector<std::string>)detailsOfRow:(NSIndexPath*)indexPath {
  return [self isRoomSection:indexPath.section] ? RoomText::details(_rooms->room((int) indexPath.row)) : RunText::details(_selection->run((int) indexPath.row));
}

- (UITableViewCell*)tableView:(UITableView*)tableView cellForRowAtIndexPath:(NSIndexPath*)indexPath {
  if ([self isToggleRow:indexPath]) {
    return [self toggleCellIn:tableView];
  }
  return [self cellIn:tableView of:[self roomOfRow:indexPath] details:[self detailsOfRow:indexPath]];
}

- (UITableViewCell*)cellIn:(UITableView*)tableView of:(const Room&)room details:(const std::vector<std::string>&)details {
  const bool                  available = room.isAvailableIn(_restricted, _files);
  UITableViewCell*            cell      = [tableView dequeueReusableCellWithIdentifier:CELL];
  UIListContentConfiguration* content   = [UIListContentConfiguration subtitleCellConfiguration];
  content.text                               = textOf(room.name());
  content.image                              = [self thumbnailOf:room];
  content.imageProperties.maximumSize        = [self thumbnailSize];
  content.imageProperties.reservedLayoutSize = [self thumbnailSize];
  content.textProperties.color               = available ? UIColor.labelColor : UIColor.secondaryLabelColor;
  [self showLinesOf:room details:details in:content];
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

- (CGSize)thumbnailSize {
  return self.traitCollection.horizontalSizeClass == UIUserInterfaceSizeClassCompact ? COMPACT_THUMBNAIL_SIZE : THUMBNAIL_SIZE;
}

- (void)showLinesOf:(const Room&)room details:(const std::vector<std::string>&)details in:(UIListContentConfiguration*)content {
  const std::vector<LobbyIcon> icons = LobbyIcons::of(room, room.snapshotsIn(_restricted, _files));
  NSString* const              lines = [self lines:room.description() details:details missing:room.missingPacksIn(_restricted, _files)];
  if (icons.empty()) {
    content.secondaryText = lines;
    return;
  }
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] initWithString:lines];
  [text insertAttributedString:[LobbyIconImages lineOf:icons font:content.secondaryTextProperties.font color:UIColor.labelColor]
                       atIndex:room.description().empty() ? 0 : textOf(room.description()).length + LINE.length];
  content.secondaryAttributedText = text;
}

- (NSString*)lines:(const std::string&)description details:(const std::vector<std::string>&)details missing:(const std::vector<std::string>&)missing {
  NSMutableArray<NSString*>* lines = [NSMutableArray array];
  if (!description.empty()) {
    [lines addObject:textOf(description)];
  }
  [lines addObject:[self lineOf:details]];
  if (!missing.empty()) {
    [lines addObject:textOf(RunText::notInTheApp(missing))];
  }
  return [lines componentsJoinedByString:LINE];
}

- (NSString*)lineOf:(const std::vector<std::string>&)details {
  NSMutableArray<NSString*>* shown = [NSMutableArray array];
  for (const std::string& detail : details) {
    [shown addObject:textOf(detail)];
  }
  return [shown componentsJoinedByString:SEPARATOR];
}

- (UIImage*)thumbnailOf:(const Room&)room {
  UIImage* screenshot = room.hasScreenshotIn(_restricted, _files) ? [UIImage imageWithContentsOfFile:textOf(room.screenshotIn(_restricted))] : nil;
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
  if ([self isToggleRow:indexPath]) {
    return {};
  }
  return [self roomOfRow:indexPath].missingPacksIn(_restricted, _files);
}

- (void)explain:(const std::vector<std::string>&)missing ofRow:(NSIndexPath*)indexPath {
  UIAlertController* alert = [UIAlertController alertControllerWithTitle:textOf([self roomOfRow:indexPath].name()) message:textOf(RunText::missingPacks(missing)) preferredStyle:UIAlertControllerStyleAlert];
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
