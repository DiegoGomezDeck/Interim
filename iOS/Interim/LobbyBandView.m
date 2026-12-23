#import "LobbyBandView.h"

static const CGFloat          GAP             = 12;
static const UILayoutPriority ALMOST_REQUIRED = UILayoutPriorityRequired - 1;

@implementation LobbyBandView {
  UIStackView*                  _stack;
  NSArray<NSLayoutConstraint*>* _margins;
}

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _stack                                           = [[UIStackView alloc] init];
    _stack.axis                                      = UILayoutConstraintAxisVertical;
    _stack.alignment                                 = UIStackViewAlignmentLeading;
    _stack.spacing                                   = GAP;
    _stack.translatesAutoresizingMaskIntoConstraints = NO;
    [self addSubview:_stack];
  }
  return self;
}

- (NSArray<UIView*>*)parts {
  return _stack.arrangedSubviews;
}

- (void)showParts:(NSArray<UIView*>*)parts insets:(UIEdgeInsets)insets {
  if (![_stack.arrangedSubviews isEqualToArray:parts]) {
    [self replacePartsBy:parts];
  }
  [NSLayoutConstraint deactivateConstraints:_margins ?: @[]];
  _margins = [self marginsWith:insets];
  [NSLayoutConstraint activateConstraints:_margins];
}

- (void)replacePartsBy:(NSArray<UIView*>*)parts {
  for (UIView* shown in _stack.arrangedSubviews) {
    [shown removeFromSuperview];
  }
  for (UIView* part in parts) {
    [_stack addArrangedSubview:part];
  }
}

- (NSArray<NSLayoutConstraint*>*)marginsWith:(UIEdgeInsets)insets {
  NSLayoutConstraint* bottom = [_stack.bottomAnchor constraintEqualToAnchor:self.bottomAnchor constant:-insets.bottom];
  NSLayoutConstraint* right  = [_stack.trailingAnchor constraintEqualToAnchor:self.trailingAnchor constant:-insets.right];
  bottom.priority = ALMOST_REQUIRED;
  right.priority  = ALMOST_REQUIRED;
  return @[
    [_stack.leadingAnchor constraintEqualToAnchor:self.leadingAnchor constant:insets.left],
    [_stack.topAnchor constraintEqualToAnchor:self.topAnchor constant:insets.top],
    right,
    bottom
  ];
}

+ (CGFloat)heightOfParts:(NSArray<UIView*>*)parts insets:(UIEdgeInsets)insets width:(CGFloat)width {
  if (parts.count == 0) {
    return 0;
  }
  LobbyBandView* band = [[LobbyBandView alloc] initWithFrame:CGRectMake(0, 0, width, 0)];
  [band showParts:parts insets:insets];
  return ceil([band systemLayoutSizeFittingSize:CGSizeMake(width, 0) withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel].height);
}

@end
