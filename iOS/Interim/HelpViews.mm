#import "HelpViews.h"

#import "HelpView.h"

static const char* const NOTHING = "<!DOCTYPE html>";

@implementation HelpViews {
  std::string _folder;
}

- (instancetype)initWithFolder:(const std::string&)folder {
  self = [super init];
  if (self) {
    _folder = folder;
  }
  return self;
}

- (void)getOneReady {
  if (_ready == nil) {
    _ready = [[HelpView alloc] initWithPage:NOTHING folder:_folder];
  }
}

- (HelpView*)viewOf:(const std::string&)page {
  if (_ready == nil) {
    return [[HelpView alloc] initWithPage:page folder:_folder];
  }
  HelpView* view = _ready;
  _ready         = nil;
  [view showPage:page];
  return view;
}

@end
