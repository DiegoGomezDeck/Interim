#import "HelpPageViewController.h"

#import "HelpView.h"
#import "LobbyPalette.h"

@implementation HelpPageViewController {
  HelpView* _helpView;
}

- (instancetype)initWithHelpView:(HelpView*)helpView title:(NSString*)title {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _helpView  = helpView;
    self.title = title;
    [self dressTheBar];
  }
  return self;
}

- (void)dressTheBar {
  UINavigationBarAppearance* bar = [[UINavigationBarAppearance alloc] init];
  [bar configureWithOpaqueBackground];
  bar.backgroundColor                      = LobbyPalette.surface;
  bar.titleTextAttributes                  = @{ NSForegroundColorAttributeName : LobbyPalette.text };
  self.navigationItem.standardAppearance   = bar;
  self.navigationItem.compactAppearance    = bar;
  self.navigationItem.scrollEdgeAppearance = bar;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = UIColor.blackColor;
  [self.view addSubview:_helpView];
}

- (void)viewDidLayoutSubviews {
  [super viewDidLayoutSubviews];
  _helpView.frame = UIEdgeInsetsInsetRect(self.view.bounds, self.view.safeAreaInsets);
}

@end
