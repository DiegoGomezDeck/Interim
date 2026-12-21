#import "RunListViewController.h"

#import "DesktopDither.h"

#include "ResourceFiles.hpp"
#include "Run.hpp"
#include "RunCatalogue.hpp"
#include "RunSelection.hpp"
#include "RunText.hpp"

#include <memory>

static NSString* const CELL                   = @"Run";
static NSString* const TOGGLE_CELL            = @"Toggle";
static NSString* const TITLE                  = @"Interim";
static NSString* const TITLE_ICON             = @"TitleIcon";
static NSString* const NO_SCREENSHOT          = @"No screenshot";
static NSString* const UNAVAILABLE            = @"Not in the app: ./fetch-resources.sh, then build again";
static NSString* const LINE                   = @"\n";
static const CGSize    THUMBNAIL_SIZE         = {160, 120};
static const CGSize    COMPACT_THUMBNAIL_SIZE = {96, 72};

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation RunListViewController {
  const RunCatalogue*           _catalogue;
  std::unique_ptr<RunSelection> _selection;
  std::string                   _restricted;
  const ResourceFiles*          _files;
  __weak id<RunListDelegate>    _delegate;
  UIImage*                      _noScreenshot;
}

- (instancetype)initWithCatalogue:(const RunCatalogue*)catalogue
                       restricted:(const std::string&)restricted
                            files:(const ResourceFiles*)files
                         delegate:(id<RunListDelegate>)delegate {
  self = [super initWithStyle:UITableViewStyleInsetGrouped];
  if (self) {
    _catalogue  = catalogue;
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
  UINavigationBarAppearance* bar = [[UINavigationBarAppearance alloc] init];
  [bar configureWithOpaqueBackground];
  self.navigationItem.scrollEdgeAppearance = bar;
  self.navigationItem.leftBarButtonItem    = [self titleIcon];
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

- (NSInteger)tableView:(UITableView*)tableView numberOfRowsInSection:(NSInteger)section {
  return _selection->size() + (_selection->canToggle() ? 1 : 0);
}

- (bool)isToggleRow:(NSIndexPath*)indexPath {
  return indexPath.row == _selection->size();
}

- (UITableViewCell*)tableView:(UITableView*)tableView cellForRowAtIndexPath:(NSIndexPath*)indexPath {
  return [self isToggleRow:indexPath] ? [self toggleCellIn:tableView] : [self runCellIn:tableView of:_selection->run((int) indexPath.row)];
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
  content.secondaryText                      = [self detailsOf:run available:available];
  content.image                              = [self thumbnailOf:run];
  content.imageProperties.maximumSize        = [self thumbnailSize];
  content.imageProperties.reservedLayoutSize = [self thumbnailSize];
  content.textProperties.color               = available ? UIColor.labelColor : UIColor.secondaryLabelColor;
  cell.contentConfiguration                  = content;
  cell.selectionStyle                        = available ? UITableViewCellSelectionStyleDefault : UITableViewCellSelectionStyleNone;
  cell.accessoryType                         = available ? UITableViewCellAccessoryDisclosureIndicator : UITableViewCellAccessoryNone;
  return cell;
}

- (CGSize)thumbnailSize {
  return self.traitCollection.horizontalSizeClass == UIUserInterfaceSizeClassCompact ? COMPACT_THUMBNAIL_SIZE : THUMBNAIL_SIZE;
}

- (NSString*)detailsOf:(const Run&)run available:(bool)available {
  NSMutableArray<NSString*>* lines = [NSMutableArray array];
  if (!run.description().empty()) {
    [lines addObject:textOf(run.description())];
  }
  [lines addObject:textOf(RunText::details(run))];
  if (!available) {
    [lines addObject:UNAVAILABLE];
  }
  return [lines componentsJoinedByString:LINE];
}

- (UIImage*)thumbnailOf:(const Run&)run {
  UIImage* screenshot = run.hasScreenshotIn(_restricted, _files) ? [UIImage imageWithContentsOfFile:textOf(run.screenshotIn(_restricted))] : nil;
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

- (NSIndexPath*)tableView:(UITableView*)tableView willSelectRowAtIndexPath:(NSIndexPath*)indexPath {
  if ([self isToggleRow:indexPath]) {
    return indexPath;
  }
  return _selection->run((int) indexPath.row).isAvailableIn(_restricted, _files) ? indexPath : nil;
}

- (void)tableView:(UITableView*)tableView didSelectRowAtIndexPath:(NSIndexPath*)indexPath {
  if ([self isToggleRow:indexPath]) {
    _selection->toggle();
    [tableView reloadData];
  }
  else {
    [_delegate runList:self didChooseRunAt:_selection->catalogueIndex((int) indexPath.row)];
  }
}

- (NSString*)tableView:(UITableView*)tableView titleForFooterInSection:(NSInteger)section {
  const std::vector<std::string>& problems = _catalogue->problems();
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
