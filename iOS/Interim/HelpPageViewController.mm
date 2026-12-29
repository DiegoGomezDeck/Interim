#import "HelpPageViewController.h"

#import "HelpView.h"
#import "LobbyBar.h"

@implementation HelpPageViewController {
  HelpView* _helpView;
  UIColor*  _ground;
}

- (instancetype)initWithHelpView:(HelpView*)helpView title:(NSString*)title ground:(UIColor*)ground {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _helpView  = helpView;
    _ground    = ground;
    self.title = title;
    [LobbyBar dress:self.navigationItem];
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = _ground;
  _helpView.backgroundColor = _ground;
  [self.view addSubview:_helpView];
}

- (void)viewWillAppear:(BOOL)animated {
  [super viewWillAppear:animated];
  [LobbyBar lightenTheBarOf:self];
}

- (void)viewDidLayoutSubviews {
  [super viewDidLayoutSubviews];
  _helpView.frame = UIEdgeInsetsInsetRect(self.view.bounds, self.view.safeAreaInsets);
}

@end
