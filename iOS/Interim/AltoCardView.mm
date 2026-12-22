#import "AltoCardView.h"

#import "InfoView.h"
#import "KeyCapCaption.h"
#import "PageGeometry.hpp"

#include "Run.hpp"
#include "RunCommand.hpp"
#include "panels/AltoCardLayout.hpp"
#include "panels/InfoText.hpp"

#include <string>
#include <vector>

static const CGFloat ALPHA     = 0.88;
static const CGFloat RADIUS    = 10;
static const CGFloat NAME_SIZE = 15;

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@interface AltoCardView () <InfoViewDelegate>
@end

@implementation AltoCardView {
  UIScrollView*           _commandsView;
  std::vector<RunCommand> _commands;
}

- (instancetype)initWithLabel:(NSString*)label run:(const Run&)run {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _commands          = run.commands();
    _nameLabel         = [[UILabel alloc] initWithFrame:CGRectZero];
    _closeButton       = [UIButton buttonWithType:UIButtonTypeClose];
    _infoView          = [[InfoView alloc] initWithLines:InfoText::ofAlto(run)];
    _commandsView      = [[UIScrollView alloc] initWithFrame:CGRectZero];
    _commandButtons    = [self buttonsOfTheCommands];
    _nameLabel.text    = label;
    _infoView.delegate  = self;
    [self styleTheCard];
    [_closeButton addTarget:self action:@selector(askToClose) forControlEvents:UIControlEventPrimaryActionTriggered];
    for (UIButton* button in _commandButtons) {
      [_commandsView addSubview:button];
    }
    for (UIView* part in @[_nameLabel, _closeButton, _infoView, _commandsView]) {
      [self addSubview:part];
    }
  }
  return self;
}

- (void)styleTheCard {
  self.backgroundColor        = [UIColor colorWithRed:0.11 green:0.12 blue:0.14 alpha:ALPHA];
  self.layer.cornerRadius     = RADIUS;
  self.clipsToBounds          = YES;
  _nameLabel.font             = [UIFont systemFontOfSize:NAME_SIZE weight:UIFontWeightSemibold];
  _nameLabel.textColor        = UIColor.whiteColor;
  _infoView.backgroundColor   = UIColor.clearColor;
  _infoView.layer.borderWidth = 0;
}

- (NSArray<UIButton*>*)buttonsOfTheCommands {
  NSMutableArray<UIButton*>* buttons = [NSMutableArray array];
  for (size_t index = 0; index < _commands.size(); index++) {
    UIButton* button                = [UIButton buttonWithType:UIButtonTypeSystem];
    button.tag                      = (NSInteger) index;
    button.backgroundColor          = [UIColor colorWithWhite:1 alpha:0.1];
    button.layer.cornerRadius       = RADIUS;
    button.titleLabel.numberOfLines = 2;
    button.titleLabel.lineBreakMode = NSLineBreakByTruncatingTail;
    [button setAttributedTitle:[AltoCardView captionOf:_commands[index]] forState:UIControlStateNormal];
    [button addTarget:self action:@selector(typeTheCommandOf:) forControlEvents:UIControlEventPrimaryActionTriggered];
    [buttons addObject:button];
  }
  return buttons;
}

+ (NSAttributedString*)captionOf:(const RunCommand&)command {
  return [KeyCapCaption captionWithTitle:stringOf(command.label()) detail:stringOf(command.text()) color:UIColor.whiteColor detailColor:UIColor.lightGrayColor];
}

- (void)typeTheCommandOf:(UIButton*)button {
  [self.delegate altoCard:self didAskToType:stringOf(_commands.at((size_t) button.tag).typed())];
}

- (void)askToClose {
  [self.delegate altoCardDidAskToClose:self];
}

- (void)infoViewDidShowHalt:(InfoView*)infoView {
  [self.delegate altoCardDidShowHalt:self];
}

- (CGSize)sizeThatFits:(CGSize)size {
  const CGFloat  infoHeight = [_infoView sizeThatFits:size].height;
  const PageSize card       = AltoCardLayout::sizeFor(PageGeometry::sizeOf(size), infoHeight, (int) _commands.size());
  return CGSizeMake(card.width(), card.height());
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const AltoCardLayout layout(PageGeometry::sizeOf(self.bounds.size), (int) _commands.size());
  _nameLabel.frame          = PageGeometry::cgRectOf(layout.nameFrame());
  _closeButton.frame        = PageGeometry::cgRectOf(layout.closeFrame());
  _infoView.frame           = PageGeometry::cgRectOf(layout.infoFrame());
  _commandsView.frame       = PageGeometry::cgRectOf(layout.commandsFrame());
  _commandsView.contentSize = CGSizeMake(layout.commandsSize().width(), layout.commandsSize().height());
  for (UIButton* button in _commandButtons) {
    button.frame = PageGeometry::cgRectOf(layout.commandFrame((int) button.tag));
  }
}

@end
