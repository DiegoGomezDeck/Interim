#import "HelpView.h"

static NSString* const TYPE_MESSAGE   = @"type";
static NSString* const OPEN_MESSAGE   = @"open";
static NSString* const ENTER_MESSAGE  = @"enter";
static NSString* const READ_MESSAGE   = @"read";
static NSString* const BROWSE_MESSAGE = @"browse";
static NSString* const TURN_MESSAGE   = @"turn";
static NSString* const HEIGHT_MESSAGE = @"height";
static NSString* const TELL_HEIGHT    = @"new ResizeObserver(() => window.webkit.messageHandlers.height.postMessage(Math.ceil(document.body.getBoundingClientRect().height))).observe(document.body)";
static NSString* const MARK_TURN      = @"document.querySelectorAll('.turns button.turn').forEach(button => button.setAttribute('aria-pressed', button.dataset.turn === '%ld'))";
static NSString* const OPEN_SECTION   = @"(name => { const sections = [...document.querySelectorAll('details[data-section]')]; sections.forEach(section => { section.open = section.dataset.section === name; }); sections.find(section => section.open && section.offsetParent !== null)?.scrollIntoView(); })('%@')";

@interface HelpMessages : NSObject <WKScriptMessageHandler>

- (instancetype)initWithHelpView:(HelpView*)helpView;

@end

@implementation HelpMessages {
  __weak HelpView* _helpView;
}

- (instancetype)initWithHelpView:(HelpView*)helpView {
  self = [super init];
  if (self) {
    _helpView = helpView;
  }
  return self;
}

- (void)userContentController:(WKUserContentController*)controller didReceiveScriptMessage:(WKScriptMessage*)message {
  if ([message.name isEqualToString:OPEN_MESSAGE]) {
    [_helpView takeDemo:message.body];
  }
  else if ([message.name isEqualToString:ENTER_MESSAGE]) {
    [_helpView takePlace:message.body];
  }
  else if ([message.name isEqualToString:READ_MESSAGE]) {
    [_helpView takeEntry:message.body];
  }
  else if ([message.name isEqualToString:BROWSE_MESSAGE]) {
    [_helpView takeSite:message.body];
  }
  else if ([message.name isEqualToString:TURN_MESSAGE]) {
    [_helpView takeTurn:message.body];
  }
  else if ([message.name isEqualToString:HEIGHT_MESSAGE]) {
    [_helpView takeHeight:message.body];
  }
  else {
    [_helpView takeMessage:message.body];
  }
}

@end

@implementation HelpView {
  NSURL* _folder;
}

- (instancetype)initWithPage:(const std::string&)page folder:(const std::string&)folder {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    WKWebViewConfiguration* configuration = [[WKWebViewConfiguration alloc] init];
    HelpMessages*           messages      = [[HelpMessages alloc] initWithHelpView:self];
    for (NSString* name in @[TYPE_MESSAGE, OPEN_MESSAGE, ENTER_MESSAGE, READ_MESSAGE, BROWSE_MESSAGE, TURN_MESSAGE, HEIGHT_MESSAGE]) {
      [configuration.userContentController addScriptMessageHandler:messages name:name];
    }
    [configuration.userContentController addUserScript:[[WKUserScript alloc] initWithSource:TELL_HEIGHT injectionTime:WKUserScriptInjectionTimeAtDocumentEnd forMainFrameOnly:YES]];
    _webView = [[WKWebView alloc] initWithFrame:CGRectZero configuration:configuration];
    [self letThePanelShowThrough];
    [self addSubview:_webView];
    _folder = [NSURL fileURLWithPath:[NSString stringWithUTF8String:folder.c_str()] isDirectory:YES];
    [self showPage:page];
  }
  return self;
}

- (void)showPage:(const std::string&)page {
  [_webView loadHTMLString:[NSString stringWithUTF8String:page.c_str()] baseURL:_folder];
}

- (void)letThePanelShowThrough {
  self.backgroundColor                = UIColor.clearColor;
  self.clipsToBounds                  = YES;
  _webView.opaque                     = NO;
  _webView.backgroundColor            = UIColor.clearColor;
  _webView.scrollView.backgroundColor = UIColor.clearColor;
}

- (void)takeMessage:(id)message {
  [self.delegate helpView:self didAskToType:message[@"typed"] onMachine:[message[@"machine"] integerValue]];
}

- (void)takeDemo:(NSString*)demo {
  [self.delegate helpView:self didAskToOpen:demo];
}

- (void)takePlace:(NSString*)place {
  [self.delegate helpView:self didAskToEnter:place];
}

- (void)takeEntry:(NSString*)entry {
  [self.delegate helpView:self didAskToRead:entry];
}

- (void)takeSite:(NSString*)site {
  [self.delegate helpView:self didAskToBrowse:[NSURL URLWithString:site]];
}

- (void)takeTurn:(NSNumber*)turn {
  [self.delegate helpView:self didAskForTurn:turn.integerValue];
}

- (void)takeHeight:(NSNumber*)height {
  if (height.doubleValue == _contentHeight) {
    return;
  }
  _contentHeight = height.doubleValue;
  if (self.heightListener != nil) {
    self.heightListener();
  }
}

- (void)markTurn:(NSInteger)turn {
  [_webView evaluateJavaScript:[NSString stringWithFormat:MARK_TURN, (long) turn] completionHandler:nil];
}

- (void)openSection:(NSString*)section {
  [_webView evaluateJavaScript:[NSString stringWithFormat:OPEN_SECTION, section] completionHandler:nil];
}

- (BOOL)scrolls {
  return _webView.scrollView.scrollEnabled;
}

- (void)setScrolls:(BOOL)scrolls {
  _webView.scrollView.scrollEnabled = scrolls;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  _webView.frame = self.bounds;
}

@end
