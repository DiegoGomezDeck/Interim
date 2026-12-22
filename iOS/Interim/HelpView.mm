#import "HelpView.h"

static NSString* const TYPE_MESSAGE = @"type";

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
  [_helpView takeMessage:message.body];
}

@end

@implementation HelpView

- (instancetype)initWithPage:(const std::string&)page folder:(const std::string&)folder {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    WKWebViewConfiguration* configuration = [[WKWebViewConfiguration alloc] init];
    [configuration.userContentController addScriptMessageHandler:[[HelpMessages alloc] initWithHelpView:self] name:TYPE_MESSAGE];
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

- (void)layoutSubviews {
  [super layoutSubviews];
  _webView.frame = self.bounds;
}

@end
