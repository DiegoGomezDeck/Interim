#import "HelpPageViewController.h"

#import "HelpView.h"
#import "LobbyBar.h"
#import "LobbyPalette.h"

@implementation HelpPageViewController {
  HelpView* _helpView;
}

- (instancetype)initWithHelpView:(HelpView*)helpView title:(NSString*)title {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _helpView  = helpView;
    self.title = title;
    [LobbyBar dress:self.navigationItem];
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = LobbyPalette.beige;
  _helpView.backgroundColor = LobbyPalette.background;
  [self.view addSubview:_helpView];
}

- (void)viewWillAppear:(BOOL)animated {
  [super viewWillAppear:animated];
  self.navigationController.navigationBar.tintColor = LobbyPalette.text;
}

- (void)viewDidLayoutSubviews {
  [super viewDidLayoutSubviews];
  _helpView.frame = UIEdgeInsetsInsetRect(self.view.bounds, self.view.safeAreaInsets);
}

@end
