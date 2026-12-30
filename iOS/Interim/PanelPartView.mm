#import "PanelPartView.h"

#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RoomPalette.h"

#include "panels/PanelPart.hpp"
#include "panels/PartTitleLayout.hpp"

static const CGFloat   RADIUS      = 12;
static const CGFloat   BORDER      = 1;
static const CGFloat   NAME_SIZE   = 15;
static const CGFloat   DETAIL_SIZE = 13;
static NSString* const CHEVRON     = @"chevron.right";

@implementation PanelPartView {
  UIImageView* _icon;
  UILabel*     _name;
  UIImageView* _chevron;
  NSInteger    _moves;
}

- (instancetype)initWithTitle:(NSString*)title symbol:(NSString*)symbol body:(UIView*)body {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _titleButton = [UIButton buttonWithType:UIButtonTypeCustom];
    _icon        = [PanelPartView imageViewOf:symbol tint:RoomPalette.accent];
    _name        = [[UILabel alloc] initWithFrame:CGRectZero];
    _detailLabel = [[UILabel alloc] initWithFrame:CGRectZero];
    _chevron     = [PanelPartView imageViewOf:CHEVRON tint:RoomPalette.secondaryText];
    [self styleThePart];
    for (UIView* piece in @[_icon, _name, _detailLabel, _chevron]) {
      [_titleButton addSubview:piece];
    }
    [_titleButton addTarget:self action:@selector(askToFoldOrUnfold) forControlEvents:UIControlEventPrimaryActionTriggered];
    [PressedLook follow:_titleButton];
    [self addSubview:_titleButton];
    [self rename:title];
    self.body   = body;
    self.folded = NO;
  }
  return self;
}

+ (UIImageView*)imageViewOf:(NSString*)symbol tint:(UIColor*)tint {
  UIImageView* view = [[UIImageView alloc] initWithImage:[UIImage systemImageNamed:symbol]];
  view.tintColor   = tint;
  view.contentMode = UIViewContentModeScaleAspectFit;
  return view;
}

- (void)styleThePart {
  self.clipsToBounds           = YES;
  self.layer.cornerRadius      = RADIUS;
  self.layer.borderWidth       = BORDER;
  self.layer.borderColor       = RoomPalette.line.CGColor;
  _titleButton.backgroundColor = RoomPalette.header;
  _titleButton.accessibilityTraits |= UIAccessibilityTraitHeader;
  _name.font                 = [UIFont systemFontOfSize:NAME_SIZE weight:UIFontWeightSemibold];
  _name.textColor            = UIColor.whiteColor;
  _detailLabel.font          = [UIFont systemFontOfSize:DETAIL_SIZE];
  _detailLabel.textColor     = RoomPalette.secondaryText;
  _detailLabel.textAlignment = NSTextAlignmentRight;
}

- (void)rename:(NSString*)title {
  _name.text                      = title;
  _titleButton.accessibilityLabel = title;
  [self setNeedsLayout];
}

- (void)setBody:(UIView*)body {
  [_body removeFromSuperview];
  _body = body;
  [self hideTheBodyOnceCovered];
  if (body != nil) {
    [self addSubview:body];
  }
  [self setNeedsLayout];
}

- (void)setFolded:(BOOL)folded {
  _folded                         = folded;
  _chevron.transform              = folded ? CGAffineTransformIdentity : CGAffineTransformMakeRotation(M_PI_2);
  _titleButton.accessibilityValue = folded ? @"Folded" : @"Unfolded";
  [self hideTheBodyOnceCovered];
}

- (void)hideTheBodyOnceCovered {
  _body.hidden = _folded && _moves == 0;
}

- (void)askToFoldOrUnfold {
  [self.delegate panelPartDidAskToFoldOrUnfold:self];
}

- (void)foldOrUnfold {
  self.folded = !_folded;
}

- (void)beginMoving {
  _moves++;
  [self hideTheBodyOnceCovered];
}

- (void)endMoving {
  _moves--;
  [self hideTheBodyOnceCovered];
  [self setNeedsLayout];
}

- (PanelPart)partWithBodyOf:(CGFloat)height {
  return _folded ? PanelPart::folded() : PanelPart::open(height);
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const CGFloat         titleHeight = PanelPart::titleHeight();
  const CGFloat         nameWidth   = ceil([_name sizeThatFits:CGSizeZero].width);
  const PartTitleLayout title(self.bounds.size.width);
  _titleButton.frame = CGRectMake(0, 0, self.bounds.size.width, titleHeight);
  _icon.frame        = PageGeometry::cgRectOf(title.iconFrame());
  _name.frame        = PageGeometry::cgRectOf(title.nameFrame(nameWidth));
  _detailLabel.frame = PageGeometry::cgRectOf(title.detailFrame(nameWidth));
  _chevron.bounds    = CGRectMake(0, 0, title.chevronFrame().width(), title.chevronFrame().height());
  _chevron.center    = CGPointMake(title.chevronFrame().midX(), title.chevronFrame().midY());
  [self placeTheBodyUnder:titleHeight];
}

- (void)placeTheBodyUnder:(CGFloat)titleHeight {
  const CGFloat uncovered = MAX(0, self.bounds.size.height - titleHeight);
  const CGFloat height    = _moves == 0 ? uncovered : MAX(uncovered, _body.bounds.size.height);
  [UIView performWithoutAnimation:^{
    self->_body.frame = CGRectMake(0, titleHeight, self.bounds.size.width, height);
    [self->_body layoutIfNeeded];
  }];
}

@end
