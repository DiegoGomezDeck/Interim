#import "UsingInterimViewController.h"

#import "HelpView.h"

static NSString* const TITLE = @"Using Interim";

@implementation UsingInterimViewController {
  HelpView* _helpView;
}

- (instancetype)initWithHelpView:(HelpView*)helpView {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _helpView  = helpView;
    self.title = TITLE;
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
