#import "HelpPageViewController.h"

#import "HelpView.h"

@implementation HelpPageViewController {
  HelpView* _helpView;
}

- (instancetype)initWithHelpView:(HelpView*)helpView title:(NSString*)title {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _helpView  = helpView;
    self.title = title;
  }
  return self;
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
