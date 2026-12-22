#import "StartChoiceViewController.h"

#include "ResourceFiles.hpp"
#include "Room.hpp"
#include "panels/MarkedText.hpp"
#include "snapshots/OfferedSnapshots.hpp"

#include <memory>

static NSString* const CELL         = @"Start";
static NSString* const QUESTION     = @"Choose where to start";
static NSString* const FROM_SCRATCH = @"Start from scratch";
static NSString* const NOT_OPENED   = @"Not opened: ";
static NSString* const LINE         = @"\n";
static const NSInteger SCRATCH_ROW  = 0;

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation StartChoiceViewController {
  std::unique_ptr<OfferedSnapshots> _offered;
  __weak id<StartChoiceDelegate>    _delegate;
}

- (instancetype)initWithRoom:(const Room&)room
                  restricted:(const std::string&)restricted
                       files:(const ResourceFiles*)files
                    delegate:(id<StartChoiceDelegate>)delegate {
  self = [super initWithStyle:UITableViewStyleInsetGrouped];
  if (self) {
    _offered   = std::make_unique<OfferedSnapshots>(room, restricted, files);
    _delegate  = delegate;
    self.title = textOf(room.name());
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  [self.tableView registerClass:UITableViewCell.class forCellReuseIdentifier:CELL];
}

- (NSString*)tableView:(UITableView*)tableView titleForHeaderInSection:(NSInteger)section {
  return QUESTION;
}

- (NSInteger)tableView:(UITableView*)tableView numberOfRowsInSection:(NSInteger)section {
  return 1 + _offered->size();
}

- (int)snapshotOfRow:(NSIndexPath*)indexPath {
  return (int) indexPath.row - 1;
}

- (UITableViewCell*)tableView:(UITableView*)tableView cellForRowAtIndexPath:(NSIndexPath*)indexPath {
  UITableViewCell*            cell    = [tableView dequeueReusableCellWithIdentifier:CELL forIndexPath:indexPath];
  UIListContentConfiguration* content = [UIListContentConfiguration subtitleCellConfiguration];
  cell.selectionStyle                 = UITableViewCellSelectionStyleDefault;
  content.text                        = FROM_SCRATCH;
  if (indexPath.row != SCRATCH_ROW) {
    [self show:[self snapshotOfRow:indexPath] in:content of:cell];
  }
  cell.contentConfiguration = content;
  return cell;
}

- (void)show:(int)index in:(UIListContentConfiguration*)content of:(UITableViewCell*)cell {
  const bool refused              = _offered->isRefused(index);
  content.text                    = textOf(_offered->snapshot(index).label());
  content.textProperties.color    = refused ? UIColor.tertiaryLabelColor : UIColor.labelColor;
  content.secondaryAttributedText = [self detailsOf:index font:content.secondaryTextProperties.font];
  cell.selectionStyle             = refused ? UITableViewCellSelectionStyleNone : UITableViewCellSelectionStyleDefault;
}

- (NSAttributedString*)detailsOf:(int)index font:(UIFont*)font {
  NSMutableAttributedString* details = [self helpOf:_offered->snapshot(index) font:font];
  if (_offered->isRefused(index)) {
    [details appendAttributedString:[[NSAttributedString alloc] initWithString:details.length > 0 ? LINE : @""]];
    [details appendAttributedString:[[NSAttributedString alloc] initWithString:[NOT_OPENED stringByAppendingString:textOf(_offered->refusal(index))]
                                                                    attributes:@{ NSForegroundColorAttributeName : UIColor.systemRedColor }]];
  }
  return details.length > 0 ? details : nil;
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
  if (indexPath.row == SCRATCH_ROW) {
    [_delegate startChoiceDidChooseScratch:self];
  }
  else if (!_offered->isRefused([self snapshotOfRow:indexPath])) {
    [self open:[self snapshotOfRow:indexPath]];
  }
}

- (void)open:(int)index {
  const std::unique_ptr<RoomSnapshot> opened = _offered->open(index);
  if (opened == nullptr) {
    [self.tableView reloadData];
    return;
  }
  [_delegate startChoice:self didOpen:*opened of:_offered->snapshot(index)];
}

@end
