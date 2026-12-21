#import "RoomScreensView.h"

#import "AltoScreenView.h"
#import "PageGeometry.hpp"

#include "room/RoomView.hpp"

@implementation RoomScreensView {
  NSArray<AltoScreenView*>* _screenViews;
  RoomView*                 _view;
}

- (instancetype)initWithScreenViews:(NSArray<AltoScreenView*>*)screenViews view:(RoomView*)view {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _screenViews         = screenViews;
    _view                = view;
    self.backgroundColor = UIColor.blackColor;
    for (AltoScreenView* screenView in screenViews) {
      [self addSubview:screenView];
    }
    [self addGestureRecognizer:[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(roomTapped:)]];
  }
  return self;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  _view->resize(PageGeometry::rectOf(self.bounds));
  for (NSUInteger machine = 0; machine < _screenViews.count; machine++) {
    _screenViews[machine].frame = PageGeometry::cgRectOf(_view->frameOf((int) machine));
  }
}

- (void)roomTapped:(UITapGestureRecognizer*)tap {
  [self tapAt:[tap locationInView:self]];
}

- (void)tapAt:(CGPoint)point {
  if (_view->tap(PageGeometry::pointOf(point))) {
    [self focusChanged];
  }
}

- (void)showOverview {
  _view->showOverview();
  [self focusChanged];
}

- (void)focusChanged {
  [self setNeedsLayout];
  [self.delegate roomScreensDidChangeFocus:self];
}

- (CGRect)frameInPage:(CGRect)page free:(CGRect)free {
  return free;
}

@end
