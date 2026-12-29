#import "LobbyTableViewController.h"

#import "LobbyBar.h"
#import "LobbyPalette.h"

@implementation LobbyTableViewController

- (instancetype)initWithTitle:(NSString*)title {
  self = [super initWithStyle:UITableViewStyleInsetGrouped];
  if (self) {
    self.title = title;
    [LobbyBar dress:self.navigationItem];
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.tableView.backgroundColor = LobbyPalette.beige;
}

- (void)viewWillAppear:(BOOL)animated {
  [super viewWillAppear:animated];
  [LobbyBar lightenTheBarOf:self];
}

- (void)tableView:(UITableView*)tableView willDisplayCell:(UITableViewCell*)cell forRowAtIndexPath:(NSIndexPath*)indexPath {
  cell.backgroundColor            = LobbyPalette.surface;
  cell.overrideUserInterfaceStyle = UIUserInterfaceStyleDark;
}

- (void)tableView:(UITableView*)tableView willDisplayHeaderView:(UIView*)view forSection:(NSInteger)section {
  ((UITableViewHeaderFooterView*) view).textLabel.textColor = LobbyPalette.background;
}

- (void)tableView:(UITableView*)tableView willDisplayFooterView:(UIView*)view forSection:(NSInteger)section {
  ((UITableViewHeaderFooterView*) view).textLabel.textColor = LobbyPalette.background;
}

@end
