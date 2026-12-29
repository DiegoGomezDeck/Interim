#import "SwitchRowView.h"

#import "RoomPalette.h"

static const CGFloat NAME_SIZE   = 15;
static const CGFloat DETAIL_SIZE = 12;
static const CGFloat GAP         = 12;

@implementation SwitchRowView {
  UILabel* _label;
}

- (instancetype)initWithName:(NSString*)name detail:(NSString*)detail {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _control                      = [[UISwitch alloc] initWithFrame:CGRectZero];
    _control.onTintColor          = RoomPalette.accent;
    _control.accessibilityLabel   = name;
    _control.accessibilityHint    = detail;
    _label                        = [[UILabel alloc] initWithFrame:CGRectZero];
    _label.numberOfLines          = 0;
    _label.attributedText         = [self textOfName:name detail:detail];
    _label.isAccessibilityElement = NO;
    [self addSubview:_label];
    [self addSubview:_control];
  }
  return self;
}

- (NSAttributedString*)textOfName:(NSString*)name detail:(NSString*)detail {
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] initWithString:name attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:NAME_SIZE], NSForegroundColorAttributeName : RoomPalette.text }];
  if (detail.length > 0) {
    [text appendAttributedString:[[NSAttributedString alloc] initWithString:[@"\n" stringByAppendingString:detail] attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:DETAIL_SIZE], NSForegroundColorAttributeName : RoomPalette.secondaryText }]];
  }
  return text;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const CGRect row  = self.bounds;
  const CGSize size = [_control sizeThatFits:row.size];
  _control.frame = CGRectMake(CGRectGetMaxX(row) - size.width, CGRectGetMidY(row) - size.height / 2, size.width, size.height);
  _label.frame   = CGRectMake(CGRectGetMinX(row), CGRectGetMinY(row), row.size.width - size.width - GAP, row.size.height);
}

@end
