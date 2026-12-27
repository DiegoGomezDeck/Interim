#import "CreditsViewController.h"

#import "LobbyBar.h"
#import "LobbyPalette.h"

#include "credits/Credits.hpp"
#include "credits/Origins.hpp"

#include <string>
#include <vector>

static NSString* const CELL    = @"Credit";
static NSString* const TITLE   = @"Credits";
static const NSInteger ORIGINS = 1;

struct CreditRow {
  std::string title;
  std::string details;
  std::string link;
};

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

static std::vector<CreditRow> rowsOf(const std::vector<Credit>& credits) {
  std::vector<CreditRow> rows;
  for (const Credit& credit : credits) {
    rows.push_back({ credit.name(), credit.contribution() + "\n" + credit.link(), credit.link() });
  }
  return rows;
}

static std::vector<CreditRow> rowsOf(const std::vector<Origin>& origins) {
  std::vector<CreditRow> rows;
  for (const Origin& origin : origins) {
    rows.push_back({ origin.name(), origin.site() + "\n" + origin.account() + "\n" + origin.link(), origin.link() });
  }
  return rows;
}

@implementation CreditsViewController {
  std::vector<std::vector<CreditRow>> _sections;
  LinkOpener                          _linkOpener;
}

- (instancetype)initWithLinkOpener:(LinkOpener)linkOpener {
  self = [super initWithStyle:UITableViewStyleInsetGrouped];
  if (self) {
    _sections   = { rowsOf(Credits::all()), rowsOf(Origins::all()) };
    _linkOpener = [linkOpener copy];
    self.title  = TITLE;
    [LobbyBar dress:self.navigationItem];
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.tableView.backgroundColor = LobbyPalette.beige;
  [self.tableView registerClass:UITableViewCell.class forCellReuseIdentifier:CELL];
}

- (void)viewWillAppear:(BOOL)animated {
  [super viewWillAppear:animated];
  self.navigationController.navigationBar.tintColor = LobbyPalette.text;
}

- (NSString*)tableView:(UITableView*)tableView titleForHeaderInSection:(NSInteger)section {
  return textOf(section == ORIGINS ? Origins::introduction() : Credits::introduction());
}

- (void)tableView:(UITableView*)tableView willDisplayHeaderView:(UIView*)view forSection:(NSInteger)section {
  ((UITableViewHeaderFooterView*) view).textLabel.textColor = LobbyPalette.background;
}

- (NSInteger)numberOfSectionsInTableView:(UITableView*)tableView {
  return (NSInteger) _sections.size();
}

- (NSInteger)tableView:(UITableView*)tableView numberOfRowsInSection:(NSInteger)section {
  return (NSInteger) _sections[(size_t) section].size();
}

- (UITableViewCell*)tableView:(UITableView*)tableView cellForRowAtIndexPath:(NSIndexPath*)indexPath {
  const CreditRow&            row     = [self rowAt:indexPath];
  UITableViewCell*            cell    = [tableView dequeueReusableCellWithIdentifier:CELL forIndexPath:indexPath];
  UIListContentConfiguration* content = [UIListContentConfiguration subtitleCellConfiguration];
  content.text                          = textOf(row.title);
  content.secondaryText                 = textOf(row.details);
  content.textProperties.color          = LobbyPalette.accent;
  content.secondaryTextProperties.color = LobbyPalette.muted;
  cell.contentConfiguration             = content;
  cell.backgroundColor                  = LobbyPalette.surface;
  return cell;
}

- (const CreditRow&)rowAt:(NSIndexPath*)indexPath {
  return _sections[(size_t) indexPath.section][(size_t) indexPath.row];
}

- (void)tableView:(UITableView*)tableView didSelectRowAtIndexPath:(NSIndexPath*)indexPath {
  [tableView deselectRowAtIndexPath:indexPath animated:YES];
  _linkOpener([NSURL URLWithString:textOf([self rowAt:indexPath].link)]);
}

@end
