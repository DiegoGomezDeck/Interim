#import "CreditsViewController.h"

#include "credits/Credits.hpp"

#include <string>
#include <vector>

static NSString* const CELL  = @"Credit";
static NSString* const TITLE = @"Credits";

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation CreditsViewController {
  std::vector<Credit> _credits;
  LinkOpener          _linkOpener;
}

- (instancetype)initWithLinkOpener:(LinkOpener)linkOpener {
  self = [super initWithStyle:UITableViewStyleInsetGrouped];
  if (self) {
    _credits    = Credits::all();
    _linkOpener = [linkOpener copy];
    self.title  = TITLE;
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  [self.tableView registerClass:UITableViewCell.class forCellReuseIdentifier:CELL];
}

- (NSString*)tableView:(UITableView*)tableView titleForHeaderInSection:(NSInteger)section {
  return textOf(Credits::introduction());
}

- (NSInteger)tableView:(UITableView*)tableView numberOfRowsInSection:(NSInteger)section {
  return (NSInteger) _credits.size();
}

- (UITableViewCell*)tableView:(UITableView*)tableView cellForRowAtIndexPath:(NSIndexPath*)indexPath {
  const Credit&               credit  = _credits[(size_t) indexPath.row];
  UITableViewCell*            cell    = [tableView dequeueReusableCellWithIdentifier:CELL forIndexPath:indexPath];
  UIListContentConfiguration* content = [UIListContentConfiguration subtitleCellConfiguration];
  content.text                 = textOf(credit.name());
  content.secondaryText        = textOf(credit.contribution() + "\n" + credit.link());
  content.textProperties.color = UIColor.tintColor;
  cell.contentConfiguration    = content;
  return cell;
}

- (void)tableView:(UITableView*)tableView didSelectRowAtIndexPath:(NSIndexPath*)indexPath {
  [tableView deselectRowAtIndexPath:indexPath animated:YES];
  _linkOpener([NSURL URLWithString:textOf(_credits[(size_t) indexPath.row].link())]);
}

@end
