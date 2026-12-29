#import "MonitorViewController.h"

#import "PageGeometry.hpp"

#include "panels/MonitorChoice.hpp"

@implementation MonitorViewController {
  MonitorChoice _choice;
  UIView*       _altos;
}

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle {
  self = [super initWithNibName:nibName bundle:bundle];
  if (self) {
    _page = [[UIView alloc] initWithFrame:CGRectZero];
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.view.backgroundColor = UIColor.blackColor;
  [self.view addSubview:_page];
}

- (void)showAltos:(UIView*)altos {
  _altos = altos;
  [_page addSubview:altos];
  [self.view setNeedsLayout];
}

- (void)turnTo:(const MonitorChoice&)choice {
  _choice = choice;
  [self.view setNeedsLayout];
}

- (void)viewDidLayoutSubviews {
  [super viewDidLayoutSubviews];
  const PageSize size = _choice.pageOn(PageGeometry::sizeOf(self.view.bounds.size));
  _page.transform = CGAffineTransformMakeRotation(_choice.quarterTurns() * M_PI_2);
  _page.bounds    = CGRectMake(0, 0, size.width(), size.height());
  _page.center    = CGPointMake(CGRectGetMidX(self.view.bounds), CGRectGetMidY(self.view.bounds));
  if (_altos.superview == _page) {
    _altos.frame = _page.bounds;
  }
}

- (void)monitorIsGone {
  if (self.whenGone != nil) {
    self.whenGone();
  }
}

@end
