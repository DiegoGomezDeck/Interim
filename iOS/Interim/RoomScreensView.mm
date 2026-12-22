#import "RoomScreensView.h"

#import "AltoScreenView.h"
#import "PageGeometry.hpp"

#include "room/RoomView.hpp"

#include <optional>

@implementation RoomScreensView {
  NSArray<AltoScreenView*>* _screenViews;
  std::shared_ptr<RoomView> _view;
}

- (instancetype)initWithScreenViews:(NSArray<AltoScreenView*>*)screenViews labels:(NSArray<NSString*>*)labels view:(std::shared_ptr<RoomView>)view {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _screenViews         = screenViews;
    _view                = view;
    _captionLabels       = [RoomScreensView captionLabelsOf:labels];
    self.backgroundColor = UIColor.clearColor;
    for (AltoScreenView* screenView in screenViews) {
      [self addSubview:screenView];
    }
    for (UILabel* caption in _captionLabels) {
      [self addSubview:caption];
    }
    [self addGestureRecognizer:[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(roomTapped:)]];
  }
  return self;
}

+ (NSArray<UILabel*>*)captionLabelsOf:(NSArray<NSString*>*)labels {
  NSMutableArray<UILabel*>* captions = [NSMutableArray array];
  for (NSString* label in labels) {
    UILabel* caption      = [[UILabel alloc] initWithFrame:CGRectZero];
    caption.text          = label;
    caption.textColor     = UIColor.lightGrayColor;
    caption.textAlignment = NSTextAlignmentCenter;
    caption.lineBreakMode = NSLineBreakByTruncatingTail;
    caption.font          = [UIFont preferredFontForTextStyle:UIFontTextStyleFootnote];
    [captions addObject:caption];
  }
  return captions;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  _view->resize(PageGeometry::rectOf(self.bounds));
  const std::optional<int> focused = _view->focused();
  for (NSUInteger machine = 0; machine < _screenViews.count; machine++) {
    _screenViews[machine].frame   = PageGeometry::cgRectOf(_view->frameOf((int) machine));
    _captionLabels[machine].frame = PageGeometry::cgRectOf(_view->captionOf((int) machine));
    [_screenViews[machine] showBorder:focused != (int) machine];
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

- (void)focusMachine:(NSInteger)machine {
  if (_view->focus((int) machine)) {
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
