#import "SwitchRowView.h"

#import "RoomPalette.h"

static const CGFloat NAME_SIZE   = 15;
static const CGFloat DETAIL_SIZE = 12;
static const CGFloat GAP         = 12;

@implementation SwitchRowView {
  UILabel*  _label;
  NSString* _name;
  NSString* _detail;
}

- (instancetype)initWithName:(NSString*)name detail:(NSString*)detail {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _control                      = [[UISwitch alloc] initWithFrame:CGRectZero];
    _control.onTintColor          = RoomPalette.accent;
    _control.accessibilityLabel   = name;
    _label                        = [[UILabel alloc] initWithFrame:CGRectZero];
    _label.numberOfLines          = 0;
    _label.isAccessibilityElement = NO;
    _name                         = [name copy];
    [self showDetail:detail];
    [self addSubview:_label];
    [self addSubview:_control];
  }
  return self;
}

- (void)showDetail:(NSString*)detail {
  _detail = [detail copy];
  [self show:_detail color:RoomPalette.secondaryText];
}

- (void)showWarning:(NSString*)warning {
  if (warning == nil) {
    [self show:_detail color:RoomPalette.secondaryText];
  }
  else {
    [self show:warning color:RoomPalette.warning];
  }
}

- (void)show:(NSString*)detail color:(UIColor*)color {
  _control.accessibilityHint = detail;
  _label.attributedText      = [self textOfName:_name detail:detail color:color];
}

- (NSAttributedString*)textOfName:(NSString*)name detail:(NSString*)detail color:(UIColor*)color {
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] initWithString:name attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:NAME_SIZE], NSForegroundColorAttributeName : RoomPalette.text }];
  if (detail.length > 0) {
    [text appendAttributedString:[[NSAttributedString alloc] initWithString:[@"\n" stringByAppendingString:detail] attributes:@{ NSFontAttributeName : [UIFont systemFontOfSize:DETAIL_SIZE], NSForegroundColorAttributeName : color }]];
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
