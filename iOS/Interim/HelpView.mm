#import "HelpView.h"

static NSString* const TYPE_MESSAGE   = @"type";
static NSString* const OPEN_MESSAGE   = @"open";
static NSString* const ENTER_MESSAGE  = @"enter";
static NSString* const READ_MESSAGE   = @"read";
static NSString* const BROWSE_MESSAGE = @"browse";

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
  else {
    [_helpView takeMessage:message.body];
  }
}

@end

@implementation HelpView

- (instancetype)initWithPage:(const std::string&)page folder:(const std::string&)folder {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    WKWebViewConfiguration* configuration = [[WKWebViewConfiguration alloc] init];
    HelpMessages*           messages      = [[HelpMessages alloc] initWithHelpView:self];
    [configuration.userContentController addScriptMessageHandler:messages name:TYPE_MESSAGE];
    [configuration.userContentController addScriptMessageHandler:messages name:OPEN_MESSAGE];
    [configuration.userContentController addScriptMessageHandler:messages name:ENTER_MESSAGE];
    [configuration.userContentController addScriptMessageHandler:messages name:READ_MESSAGE];
    [configuration.userContentController addScriptMessageHandler:messages name:BROWSE_MESSAGE];
    _webView = [[WKWebView alloc] initWithFrame:CGRectZero configuration:configuration];
    [self letThePanelShowThrough];
    [self addSubview:_webView];
    [_webView loadHTMLString:[NSString stringWithUTF8String:page.c_str()]
                     baseURL:[NSURL fileURLWithPath:[NSString stringWithUTF8String:folder.c_str()] isDirectory:YES]];
  }
  return self;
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

- (void)layoutSubviews {
  [super layoutSubviews];
  _webView.frame = self.bounds;
}

@end
