#import "QuestionViewController.h"

#import "RoomPalette.h"

static NSString* const         OK           = @"OK";
static NSString* const         CANCEL       = @"Cancel";
static NSString* const         RETURN       = @"\r";
static const CGFloat           DIMNESS      = 0.5;
static const CGFloat           WIDEST       = 340;
static const CGFloat           MARGIN       = 16;
static const CGFloat           PADDING      = 20;
static const CGFloat           RADIUS       = 14;
static const CGFloat           BORDER       = 1;
static const CGFloat           TITLE_SIZE   = 18;
static const CGFloat           MESSAGE_SIZE = 15;
static const CGFloat           LINE_SPACING = 3;
static const CGFloat           UNDER_TITLE  = 8;
static const CGFloat           UNDER_TEXT   = 20;
static const CGFloat           GAP          = 10;
static const CGFloat           ANSWER       = 48;
static const CGFloat           FIELD        = 44;
static const UILayoutPriority  IF_IT_FITS   = 600;

@implementation QuestionViewController {
  NSMutableArray<QuestionAnswer*>* _offered;
  UIStackView*                     _pieces;
  UIStackView*                     _row;
  QuestionAnswer*                  _answerOfReturn;
}

+ (instancetype)telling:(NSString*)title because:(NSString*)reason {
  QuestionViewController* told = [[self alloc] initWithTitle:title message:reason];
  [told offerFirst:OK andThen:^{}];
  return told;
}

+ (instancetype)asking:(NSString*)title warning:(NSString*)warning confirmation:(NSString*)confirmation andThen:(void (^)(void))confirmed {
  QuestionViewController* asked  = [[self alloc] initWithTitle:title message:warning];
  QuestionAnswer*         cancel = [asked offer:CANCEL andThen:^{}];
  [asked offerFirst:confirmation andThen:confirmed];
  asked->_answerOfReturn = cancel;
  return asked;
}

- (instancetype)initWithTitle:(NSString*)title message:(NSString*)message {
  self = [super initWithNibName:nil bundle:nil];
  if (self) {
    _offered                        = [NSMutableArray array];
    _titleLabel                     = [QuestionViewController labelOf:[UIFont systemFontOfSize:TITLE_SIZE weight:UIFontWeightBold] color:RoomPalette.text];
    _messageLabel                   = [QuestionViewController labelOf:[UIFont systemFontOfSize:MESSAGE_SIZE] color:RoomPalette.secondaryText];
    _row                            = [[UIStackView alloc] init];
    _row.spacing                    = GAP;
    _row.distribution               = UIStackViewDistributionFillEqually;
    _pieces                         = [[UIStackView alloc] initWithArrangedSubviews:@[ _titleLabel, [self scrollOfTheMessage], _row ]];
    _pieces.axis                    = UILayoutConstraintAxisVertical;
    _pieces.spacing                 = UNDER_TEXT;
    self.title                      = title;
    self.message                    = message;
    self.modalPresentationStyle     = UIModalPresentationOverFullScreen;
    self.modalTransitionStyle       = UIModalTransitionStyleCrossDissolve;
    self.overrideUserInterfaceStyle = UIUserInterfaceStyleDark;
    _titleLabel.text                = title;
    _titleLabel.accessibilityTraits = UIAccessibilityTraitHeader;
    [_pieces setCustomSpacing:UNDER_TITLE afterView:_titleLabel];
    [_row.heightAnchor constraintGreaterThanOrEqualToConstant:ANSWER].active = YES;
  }
  return self;
}

+ (UILabel*)labelOf:(UIFont*)font color:(UIColor*)color {
  UILabel* label      = [[UILabel alloc] initWithFrame:CGRectZero];
  label.font          = font;
  label.textColor     = color;
  label.numberOfLines = 0;
  return label;
}

- (UIScrollView*)scrollOfTheMessage {
  UIScrollView*       scroll = [[UIScrollView alloc] initWithFrame:CGRectZero];
  NSLayoutConstraint* whole  = [scroll.heightAnchor constraintEqualToAnchor:_messageLabel.heightAnchor];
  whole.priority             = IF_IT_FITS;
  _messageLabel.translatesAutoresizingMaskIntoConstraints = NO;
  [scroll addSubview:_messageLabel];
  [NSLayoutConstraint activateConstraints:@[
    [_messageLabel.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor],
    [_messageLabel.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor],
    [_messageLabel.leadingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.leadingAnchor],
    [_messageLabel.trailingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.trailingAnchor],
    [_messageLabel.widthAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.widthAnchor],
    whole
  ]];
  return scroll;
}

- (void)setMessage:(NSString*)message {
  NSMutableParagraphStyle* lines = [[NSMutableParagraphStyle alloc] init];
  lines.lineSpacing              = LINE_SPACING;
  _message                       = [message copy];
  _messageLabel.attributedText   = [[NSAttributedString alloc] initWithString:message attributes:@{ NSParagraphStyleAttributeName : lines }];
}

- (NSArray<QuestionAnswer*>*)answers {
  return _offered;
}

- (QuestionAnswer*)offer:(NSString*)title andThen:(void (^)(void))chosen {
  return [self add:[[QuestionAnswer alloc] initWithTitle:title first:NO andThen:chosen]];
}

- (QuestionAnswer*)offerFirst:(NSString*)title andThen:(void (^)(void))chosen {
  return [self add:[[QuestionAnswer alloc] initWithTitle:title first:YES andThen:chosen]];
}

- (QuestionAnswer*)add:(QuestionAnswer*)answer {
  _answerOfReturn = answer;
  [_offered addObject:answer];
  [_row addArrangedSubview:answer.button];
  [answer.button addTarget:self action:@selector(tapped:) forControlEvents:UIControlEventPrimaryActionTriggered];
  return answer;
}

- (UITextField*)askForTextLike:(NSString*)proposal {
  _field                    = [[UITextField alloc] initWithFrame:CGRectZero];
  _field.text               = proposal;
  _field.font               = [UIFont systemFontOfSize:MESSAGE_SIZE];
  _field.textColor          = RoomPalette.text;
  _field.backgroundColor    = RoomPalette.background;
  _field.borderStyle        = UITextBorderStyleRoundedRect;
  _field.accessibilityLabel = self.title;
  [_field.heightAnchor constraintEqualToConstant:FIELD].active = YES;
  [_pieces insertArrangedSubview:_field atIndex:_pieces.arrangedSubviews.count - 1];
  return _field;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  _card                                 = [[UIView alloc] initWithFrame:CGRectZero];
  _card.backgroundColor                 = RoomPalette.surface;
  _card.layer.cornerRadius              = RADIUS;
  _card.layer.borderWidth               = BORDER;
  _card.layer.borderColor               = RoomPalette.faint.CGColor;
  _card.accessibilityViewIsModal        = YES;
  self.view.backgroundColor             = [UIColor.blackColor colorWithAlphaComponent:DIMNESS];
  _card.translatesAutoresizingMaskIntoConstraints   = NO;
  _pieces.translatesAutoresizingMaskIntoConstraints = NO;
  [self.view addSubview:_card];
  [_card addSubview:_pieces];
  [self placeTheCard];
}

- (void)placeTheCard {
  UILayoutGuide*      free   = [[UILayoutGuide alloc] init];
  UILayoutGuide*      page   = self.view.safeAreaLayoutGuide;
  NSLayoutConstraint* widest = [_card.widthAnchor constraintEqualToConstant:WIDEST];
  widest.priority            = UILayoutPriorityDefaultHigh;
  [self.view addLayoutGuide:free];
  [NSLayoutConstraint activateConstraints:@[
    [free.topAnchor constraintEqualToAnchor:page.topAnchor],
    [free.bottomAnchor constraintEqualToAnchor:self.view.keyboardLayoutGuide.topAnchor],
    [_card.centerXAnchor constraintEqualToAnchor:page.centerXAnchor],
    [_card.centerYAnchor constraintEqualToAnchor:free.centerYAnchor],
    [_card.topAnchor constraintGreaterThanOrEqualToAnchor:free.topAnchor constant:MARGIN],
    [_card.widthAnchor constraintLessThanOrEqualToAnchor:page.widthAnchor constant:-2 * MARGIN],
    widest,
    [_pieces.topAnchor constraintEqualToAnchor:_card.topAnchor constant:PADDING],
    [_pieces.bottomAnchor constraintEqualToAnchor:_card.bottomAnchor constant:-PADDING],
    [_pieces.leadingAnchor constraintEqualToAnchor:_card.leadingAnchor constant:PADDING],
    [_pieces.trailingAnchor constraintEqualToAnchor:_card.trailingAnchor constant:-PADDING]
  ]];
}

- (void)viewDidAppear:(BOOL)animated {
  [super viewDidAppear:animated];
  [_field ?: self becomeFirstResponder];
}

- (BOOL)canBecomeFirstResponder {
  return YES;
}

- (NSArray<UIKeyCommand*>*)keyCommands {
  NSArray<UIKeyCommand*>* commands = @[ [UIKeyCommand keyCommandWithInput:RETURN modifierFlags:0 action:@selector(answerWithReturn)],
                                        [UIKeyCommand keyCommandWithInput:UIKeyInputEscape modifierFlags:0 action:@selector(turnDown)] ];
  for (UIKeyCommand* command in commands) {
    command.wantsPriorityOverSystemBehavior = YES;
  }
  return commands;
}

- (BOOL)accessibilityPerformEscape {
  [self turnDown];
  return YES;
}

- (void)answerWithReturn {
  [self answer:_answerOfReturn];
}

- (void)turnDown {
  [self answer:_offered.firstObject];
}

- (void)tapped:(UIButton*)button {
  for (QuestionAnswer* answer in _offered) {
    if (answer.button == button) {
      [self answer:answer];
    }
  }
}

- (void)answer:(QuestionAnswer*)answer {
  if (_isAnswered || !answer.button.enabled) {
    return;
  }
  _isAnswered = YES;
  UIViewController* asker = self.presentingViewController;
  [asker dismissViewControllerAnimated:YES completion:^{
    [asker becomeFirstResponder];
    answer.chosen();
  }];
}

@end
