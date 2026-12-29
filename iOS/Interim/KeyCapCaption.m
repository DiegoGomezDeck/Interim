#import "KeyCapCaption.h"

static const CGFloat TITLE_SIZE  = 13;
static const CGFloat DETAIL_SIZE = 10;

@implementation KeyCapCaption

+ (NSAttributedString*)captionWithTitle:(NSString*)title detail:(NSString*)detail color:(UIColor*)color {
  NSMutableAttributedString* caption = [[NSMutableAttributedString alloc] initWithString:title attributes:@{
    NSFontAttributeName : [UIFont boldSystemFontOfSize:TITLE_SIZE],
    NSForegroundColorAttributeName : color
  }];
  if (detail.length > 0) {
    [caption appendAttributedString:[self lineWith:detail color:color]];
  }
  return caption;
}

+ (NSAttributedString*)lineWith:(NSString*)detail color:(UIColor*)color {
  return [[NSAttributedString alloc] initWithString:[NSString stringWithFormat:@"\n%@", detail] attributes:@{
    NSFontAttributeName : [UIFont systemFontOfSize:DETAIL_SIZE],
    NSForegroundColorAttributeName : color
  }];
}

@end
