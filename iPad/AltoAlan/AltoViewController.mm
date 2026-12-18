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
  [self fitScreenView];
}

- (void)fitScreenView {
  const CGSize        size      = _screenView.intrinsicContentSize;
  NSLayoutConstraint* fillWidth = [_screenView.widthAnchor constraintEqualToAnchor:self.view.widthAnchor];
  fillWidth.priority                                    = UILayoutPriorityRequired - 1;
  _screenView.translatesAutoresizingMaskIntoConstraints = NO;
  [NSLayoutConstraint activateConstraints:@[
    fillWidth,
    [_screenView.widthAnchor constraintEqualToAnchor:_screenView.heightAnchor multiplier:size.width / size.height],
    [_screenView.widthAnchor constraintLessThanOrEqualToAnchor:self.view.widthAnchor],
    [_screenView.heightAnchor constraintLessThanOrEqualToAnchor:self.view.heightAnchor],
    [_screenView.centerXAnchor constraintEqualToAnchor:self.view.centerXAnchor],
    [_screenView.centerYAnchor constraintEqualToAnchor:self.view.centerYAnchor],
  ]];
}

- (BOOL)prefersStatusBarHidden {
  return YES;
}

@end
