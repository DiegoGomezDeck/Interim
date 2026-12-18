#import "KeyCapCaption.h"

static const CGFloat TITLE_SIZE  = 13;
static const CGFloat DETAIL_SIZE = 10;

@implementation KeyCapCaption

+ (NSAttributedString*)captionWithTitle:(NSString*)title detail:(NSString*)detail color:(UIColor*)color detailColor:(UIColor*)detailColor {
  NSMutableAttributedString* caption = [[NSMutableAttributedString alloc] initWithString:title attributes:@{
    NSFontAttributeName : [UIFont boldSystemFontOfSize:TITLE_SIZE],
    NSForegroundColorAttributeName : color
  }];
  [caption appendAttributedString:[[NSAttributedString alloc] initWithString:[NSString stringWithFormat:@"\n%@", detail] attributes:@{
    NSFontAttributeName : [UIFont systemFontOfSize:DETAIL_SIZE],
    NSForegroundColorAttributeName : detailColor
  }]];
  return caption;
}

@end
