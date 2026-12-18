#import "AltoViewController.h"

#import "AltoScreenView.h"

@implementation AltoViewController {
  AltoScreenView* _screenView;
}

- (instancetype)initWithScreenView:(AltoScreenView*)screenView {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _screenView = screenView;
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = UIColor.blackColor;
  [self.view addSubview:_screenView];
  _screenView.translatesAutoresizingMaskIntoConstraints = NO;
  [NSLayoutConstraint activateConstraints:@[
    [_screenView.centerXAnchor constraintEqualToAnchor:self.view.centerXAnchor],
    [_screenView.centerYAnchor constraintEqualToAnchor:self.view.centerYAnchor],
  ]];
}

- (BOOL)prefersStatusBarHidden {
  return YES;
}

@end
