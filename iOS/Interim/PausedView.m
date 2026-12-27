#import "PausedView.h"

#import "PressedLook.h"
#import "RoomPalette.h"

static NSString* const PAUSED        = @"Paused";
static NSString* const RESUME        = @"Resume";
static NSString* const RESUME_SYMBOL = @"play.fill";
static const CGFloat   DARKNESS      = 0.8;
static const CGFloat   RADIUS        = 14;
static const CGFloat   BUTTON_RADIUS = 10;
static const CGFloat   WORD_SIZE     = 17;
static const CGFloat   BUTTON_SIZE   = 15;
static const CGFloat   SYMBOL_GAP    = 6;
static const CGFloat   SIDE          = 20;
static const CGFloat   TOP           = 16;
static const CGFloat   GAP           = 12;
static const CGFloat   WORD_HEIGHT   = 22;
static const CGFloat   BUTTON_WIDTH  = 140;
static const CGFloat   BUTTON_HEIGHT = 48;

@implementation PausedView

- (instancetype)initWithFrame:(CGRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    _wordLabel               = [[UILabel alloc] initWithFrame:CGRectZero];
    _wordLabel.text          = PAUSED;
    _wordLabel.font          = [UIFont systemFontOfSize:WORD_SIZE weight:UIFontWeightSemibold];
    _wordLabel.textColor     = UIColor.whiteColor;
    _wordLabel.textAlignment = NSTextAlignmentCenter;
    _resumeButton            = [UIButton buttonWithConfiguration:[self resumeConfiguration] primaryAction:nil];
    self.backgroundColor     = [UIColor.blackColor colorWithAlphaComponent:DARKNESS];
    self.layer.cornerRadius  = RADIUS;
    [PressedLook follow:_resumeButton];
    [self addSubview:_wordLabel];
    [self addSubview:_resumeButton];
  }
  return self;
}

- (UIButtonConfiguration*)resumeConfiguration {
  UIButtonConfiguration* configuration = [UIButtonConfiguration filledButtonConfiguration];
  NSDictionary*          attributes    = @{ NSFontAttributeName : [UIFont systemFontOfSize:BUTTON_SIZE weight:UIFontWeightSemibold] };
  configuration.attributedTitle            = [[NSAttributedString alloc] initWithString:RESUME attributes:attributes];
  configuration.image                      = [UIImage systemImageNamed:RESUME_SYMBOL];
  configuration.imagePadding               = SYMBOL_GAP;
  configuration.baseForegroundColor        = RoomPalette.background;
  configuration.cornerStyle                = UIButtonConfigurationCornerStyleFixed;
  configuration.background.backgroundColor = RoomPalette.accent;
  configuration.background.cornerRadius    = BUTTON_RADIUS;
  return configuration;
}

- (CGSize)sizeThatFits:(CGSize)size {
  return CGSizeMake(SIDE + BUTTON_WIDTH + SIDE, TOP + WORD_HEIGHT + GAP + BUTTON_HEIGHT + TOP);
}

- (void)layoutSubviews {
  [super layoutSubviews];
  _wordLabel.frame    = CGRectMake(SIDE, TOP, BUTTON_WIDTH, WORD_HEIGHT);
  _resumeButton.frame = CGRectMake(SIDE, CGRectGetMaxY(_wordLabel.frame) + GAP, BUTTON_WIDTH, BUTTON_HEIGHT);
}

@end
