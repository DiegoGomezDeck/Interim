#import "AltoCardView.h"

#import "CloseButton.h"
#import "InfoView.h"
#import "PageGeometry.hpp"
#import "PrintTrayView.h"
#import "RunCommandsMenu.h"
#import "ShareSheet.h"

#include "Run.hpp"
#include "RunCommand.hpp"
#include "panels/AltoCardLayout.hpp"
#include "panels/InfoText.hpp"

#include <string>
#include <vector>

static const CGFloat ALPHA         = 0.88;
static const CGFloat BUTTON_ALPHA  = 0.1;
static const CGFloat RADIUS        = 10;
static const CGFloat NAME_SIZE     = 15;
static const CGFloat LABEL_SIZE    = 13;
static const CGFloat TEXT_SIZE     = 11;
static const CGFloat CHEVRON_SIZE  = 11;
static const CGFloat COMMAND_INSET = 10;

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@interface AltoCardView () <InfoViewDelegate>
@end

@implementation AltoCardView {
  std::vector<RunCommand> _commands;
  NSInteger               _chosen;
  BOOL                    _isOn;
  NSString*               _screenshotName;
}

- (instancetype)initWithLabel:(NSString*)label run:(const Run&)run {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _commands          = run.commands();
    _nameLabel         = [[UILabel alloc] initWithFrame:CGRectZero];
    _powerButton       = [UIButton buttonWithConfiguration:[AltoCardView commandConfiguration] primaryAction:nil];
    _closeButton       = [CloseButton onDark];
    _infoView          = [[InfoView alloc] initWithLines:InfoText::ofAlto(run)];
    _printTrayView     = [PrintTrayView trayOf:run];
    _screenshotButton  = [UIButton buttonWithConfiguration:[AltoCardView screenshotConfiguration] primaryAction:nil];
    _screenshotName    = [stringOf(run.file()).lastPathComponent.stringByDeletingPathExtension stringByAppendingPathExtension:@"png"];
    _commandListButton = [UIButton buttonWithConfiguration:[AltoCardView commandListConfiguration] primaryAction:nil];
    _typeButton        = [UIButton buttonWithConfiguration:[AltoCardView typeConfiguration] primaryAction:nil];
    _nameLabel.text    = label;
    _infoView.delegate = self;
    [self styleTheCard];
    [self offerTheCommands];
    _powerButton.hidden = !run.hasPowerButton();
    [self showPower:YES];
    [_powerButton addTarget:self action:@selector(askForPower) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_closeButton addTarget:self action:@selector(askToClose) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_screenshotButton addTarget:self action:@selector(shareTheScreenshot) forControlEvents:UIControlEventPrimaryActionTriggered];
    [_typeButton addTarget:self action:@selector(typeTheChosenCommand) forControlEvents:UIControlEventPrimaryActionTriggered];
    for (UIView* part in @[_nameLabel, _powerButton, _closeButton, _infoView, _screenshotButton, _commandListButton, _typeButton]) {
      [self addSubview:part];
    }
    if ([self hasPrinter]) {
      [self addSubview:_printTrayView];
    }
  }
  return self;
}

- (BOOL)hasPrinter {
  return _printTrayView != nil;
}

- (void)styleTheCard {
  self.backgroundColor        = [UIColor colorWithRed:0.11 green:0.12 blue:0.14 alpha:ALPHA];
  self.layer.cornerRadius     = RADIUS;
  self.clipsToBounds          = YES;
  _nameLabel.font             = [UIFont systemFontOfSize:NAME_SIZE weight:UIFontWeightSemibold];
  _nameLabel.textColor        = UIColor.whiteColor;
  _nameLabel.numberOfLines    = 2;
  _infoView.backgroundColor   = UIColor.clearColor;
  _infoView.layer.borderWidth = 0;
}

+ (UIButtonConfiguration*)commandListConfiguration {
  UIButtonConfiguration* configuration               = [self commandConfiguration];
  configuration.image                                = [UIImage systemImageNamed:@"chevron.up.chevron.down"];
  configuration.imagePlacement                       = NSDirectionalRectEdgeTrailing;
  configuration.preferredSymbolConfigurationForImage = [UIImageSymbolConfiguration configurationWithPointSize:CHEVRON_SIZE];
  configuration.titleAlignment                       = UIButtonConfigurationTitleAlignmentLeading;
  configuration.titleLineBreakMode                   = NSLineBreakByTruncatingTail;
  configuration.subtitleLineBreakMode                = NSLineBreakByTruncatingTail;
  configuration.contentInsets                        = NSDirectionalEdgeInsetsMake(0, COMMAND_INSET, 0, COMMAND_INSET);
  return configuration;
}

+ (UIButtonConfiguration*)typeConfiguration {
  UIButtonConfiguration* configuration = [self commandConfiguration];
  configuration.image                  = [UIImage systemImageNamed:@"play.fill"];
  configuration.contentInsets          = NSDirectionalEdgeInsetsZero;
  return configuration;
}

+ (UIButtonConfiguration*)screenshotConfiguration {
  UIButtonConfiguration* configuration = [self commandConfiguration];
  configuration.contentInsets          = NSDirectionalEdgeInsetsZero;
  configuration.attributedTitle        = [self text:"Screenshot" font:[UIFont boldSystemFontOfSize:LABEL_SIZE] color:UIColor.whiteColor];
  return configuration;
}

+ (UIButtonConfiguration*)commandConfiguration {
  UIButtonConfiguration* configuration     = [UIButtonConfiguration plainButtonConfiguration];
  configuration.baseForegroundColor        = UIColor.whiteColor;
  configuration.cornerStyle                = UIButtonConfigurationCornerStyleFixed;
  configuration.background.backgroundColor = [UIColor colorWithWhite:1 alpha:BUTTON_ALPHA];
  configuration.background.cornerRadius    = RADIUS;
  return configuration;
}

- (void)showPower:(BOOL)on {
  _isOn                                = on;
  NSString*              asked         = on ? @"Power off" : @"Power on";
  UIButtonConfiguration* configuration = _powerButton.configuration;
  configuration.contentInsets          = NSDirectionalEdgeInsetsZero;
  configuration.attributedTitle        = [AltoCardView text:asked.UTF8String font:[UIFont boldSystemFontOfSize:LABEL_SIZE] color:UIColor.whiteColor];
  _powerButton.configuration           = configuration;
  _powerButton.accessibilityLabel      = [NSString stringWithFormat:@"%@, %@", asked, _nameLabel.text];
  _typeButton.enabled                  = on;
  [_infoView showPower:on];
}

- (void)offerTheCommands {
  _commandListButton.contentHorizontalAlignment = UIControlContentHorizontalAlignmentFill;
  _commandListButton.showsMenuAsPrimaryAction   = YES;
  _commandListButton.hidden                     = _commands.empty();
  _typeButton.hidden                            = _commands.empty();
  _typeButton.accessibilityLabel                = @"Type the command";
  if (!_commands.empty()) {
    [self chooseCommandAt:0];
  }
}

- (void)chooseCommandAt:(NSInteger)index {
  _chosen                              = index;
  const RunCommand&      command       = [self chosenCommand];
  UIButtonConfiguration* configuration = _commandListButton.configuration;
  configuration.attributedTitle        = [AltoCardView text:command.label() font:[UIFont boldSystemFontOfSize:LABEL_SIZE] color:UIColor.whiteColor];
  configuration.attributedSubtitle     = [AltoCardView text:command.text() font:[UIFont monospacedSystemFontOfSize:TEXT_SIZE weight:UIFontWeightRegular] color:UIColor.lightGrayColor];
  _commandListButton.configuration     = configuration;
  _commandListButton.menu              = [self commandsMenu];
}

- (const RunCommand&)chosenCommand {
  return _commands.at((size_t) _chosen);
}

- (UIMenu*)commandsMenu {
  __weak AltoCardView* weakSelf = self;
  UIMenu*              menu     = [RunCommandsMenu menuOf:_commands choose:^(NSInteger index) {
    [weakSelf chooseCommandAt:index];
  }];
  ((UIAction*) menu.children[(NSUInteger) _chosen]).state = UIMenuElementStateOn;
  return menu;
}

+ (NSAttributedString*)text:(const std::string&)text font:(UIFont*)font color:(UIColor*)color {
  return [[NSAttributedString alloc] initWithString:stringOf(text) attributes:@{ NSFontAttributeName : font, NSForegroundColorAttributeName : color }];
}

- (void)typeTheChosenCommand {
  [self.delegate altoCard:self didAskToType:stringOf([self chosenCommand].typed())];
}

- (NSURL*)screenshotFile {
  UIImage* screen = self.screenProvider();
  return screen == nil ? nil : [ShareSheet write:UIImagePNGRepresentation(screen) named:_screenshotName];
}

- (void)shareTheScreenshot {
  NSURL* file = self.screenshotFile;
  if (file != nil) {
    [ShareSheet share:@[ file ] from:_screenshotButton];
  }
}

- (void)askForPower {
  [self.delegate altoCard:self didAskForPower:!_isOn];
}

- (void)askToClose {
  [self.delegate altoCardDidAskToClose:self];
}

- (void)infoViewDidShowHalt:(InfoView*)infoView {
  [self.delegate altoCardDidShowHalt:self];
}

- (CGSize)sizeThatFits:(CGSize)size {
  const CGFloat  infoHeight = [_infoView sizeThatFits:size].height;
  const PageSize card       = AltoCardLayout::sizeFor(PageGeometry::sizeOf(size), infoHeight, !_commands.empty(), [self hasPrinter]);
  return CGSizeMake(card.width(), card.height());
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const AltoCardLayout layout(PageGeometry::sizeOf(self.bounds.size), !_commands.empty(), !_powerButton.hidden, [self hasPrinter]);
  _nameLabel.frame         = PageGeometry::cgRectOf(layout.nameFrame());
  _powerButton.frame       = PageGeometry::cgRectOf(layout.powerFrame());
  _closeButton.frame       = PageGeometry::cgRectOf(layout.closeFrame());
  _infoView.frame          = PageGeometry::cgRectOf(layout.infoFrame());
  _printTrayView.frame     = PageGeometry::cgRectOf(layout.printerFrame());
  _screenshotButton.frame  = PageGeometry::cgRectOf(layout.screenshotFrame());
  _commandListButton.frame = PageGeometry::cgRectOf(layout.commandListFrame());
  _typeButton.frame        = PageGeometry::cgRectOf(layout.typeFrame());
}

@end
