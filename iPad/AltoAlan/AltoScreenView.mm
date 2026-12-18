#import "AltoScreenView.h"

#import "AltoScreenImage.hpp"

#include <memory>

@implementation AltoScreenView {
  CGSize                           _size;
  std::unique_ptr<AltoScreenImage> _image;
}

- (instancetype)initWithScreen:(const AltoScreen*)screen {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _size                          = CGSizeMake(screen->width(), screen->height());
    _image                         = std::make_unique<AltoScreenImage>(screen);
    self.layer.magnificationFilter = kCAFilterNearest;
  }
  return self;
}

- (CGSize)intrinsicContentSize {
  return _size;
}

- (void)showFrame {
  self.layer.contents = (__bridge id) _image->paint().CGImage;
}

@end
