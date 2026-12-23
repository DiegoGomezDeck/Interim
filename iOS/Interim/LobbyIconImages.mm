#import "LobbyIconImages.h"

static NSString* const SPACE = @"  ";

@implementation LobbyIconImages

+ (NSDictionary<NSString*, NSString*>*)symbols {
  return @{
    @"ready" : @"play.circle",
    @"smalltalk" : @"balloon",
    @"games" : @"gamecontroller",
    @"demos" : @"sparkles",
    @"office" : @"doc.text",
    @"network" : @"network",
    @"programming" : @"chevron.left.forwardslash.chevron.right",
    @"tests" : @"checklist",
    @"system" : @"cpu",
    @"sound" : @"speaker.wave.2",
    @"printer" : @"printer",
  };
}

+ (NSAttributedString*)lineOf:(const std::vector<LobbyIcon>&)icons font:(UIFont*)font color:(UIColor*)color {
  NSMutableAttributedString* line = [[NSMutableAttributedString alloc] init];
  for (const LobbyIcon& icon : icons) {
    [line appendAttributedString:[NSAttributedString attributedStringWithAttachment:[self attachmentOf:icon font:font color:color]]];
    [line appendAttributedString:[[NSAttributedString alloc] initWithString:SPACE]];
  }
  return line;
}

+ (NSTextAttachment*)attachmentOf:(const LobbyIcon&)icon font:(UIFont*)font color:(UIColor*)color {
  NSString*         symbol     = [self symbols][[NSString stringWithUTF8String:icon.name().c_str()]];
  UIImage*          image      = [UIImage systemImageNamed:symbol withConfiguration:[UIImageSymbolConfiguration configurationWithFont:font]];
  NSTextAttachment* attachment = [NSTextAttachment textAttachmentWithImage:[image imageWithTintColor:color]];
  attachment.accessibilityLabel = [NSString stringWithUTF8String:icon.title().c_str()];
  return attachment;
}

@end
