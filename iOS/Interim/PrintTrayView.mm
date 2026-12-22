#import "PrintTrayView.h"

static const CGFloat SPACING          = 8;
static const CGFloat BUTTON_HEIGHT    = 44;
static const CGFloat THUMBNAIL_PIXELS = 444;

@implementation PrintTrayView {
  NSString*                     _pdfName;
  UIScrollView*                 _pages;
  NSMutableArray<UIImageView*>* _thumbnails;
}

- (instancetype)initWithPDFName:(NSString*)pdfName {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _pdfName             = [pdfName copy];
    _pages               = [[UIScrollView alloc] initWithFrame:CGRectZero];
    _thumbnails          = [NSMutableArray array];
    _shareButton         = [UIButton buttonWithType:UIButtonTypeSystem];
    _shareButton.enabled = NO;
    [_shareButton setTitle:@"Share PDF" forState:UIControlStateNormal];
    [_shareButton addTarget:self action:@selector(sharePDF) forControlEvents:UIControlEventPrimaryActionTriggered];
    _pages.accessibilityLabel = @"Printer";
    [self addSubview:_pages];
    [self addSubview:_shareButton];
  }
  return self;
}

- (NSArray<UIImage*>*)pageImages {
  NSMutableArray<UIImage*>* images = [NSMutableArray array];
  for (UIImageView* thumbnail in _thumbnails) {
    [images addObject:thumbnail.image];
  }
  return images;
}

+ (UIImage*)thumbnailOf:(UIImage*)sheet {
  UIGraphicsImageRendererFormat* format = [UIGraphicsImageRendererFormat defaultFormat];
  const CGSize                   size   = CGSizeMake(THUMBNAIL_PIXELS * sheet.size.width / sheet.size.height, THUMBNAIL_PIXELS);
  format.scale  = 1;
  format.opaque = YES;
  return [[[UIGraphicsImageRenderer alloc] initWithSize:size format:format] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    [sheet drawInRect:CGRectMake(0, 0, size.width, size.height)];
  }];
}

- (void)addPage:(UIImage*)image {
  UIImageView* thumbnail       = [[UIImageView alloc] initWithImage:[PrintTrayView thumbnailOf:image]];
  thumbnail.contentMode        = UIViewContentModeScaleAspectFit;
  thumbnail.backgroundColor    = UIColor.whiteColor;
  thumbnail.accessibilityLabel = [NSString stringWithFormat:@"Page %lu", (unsigned long) (_thumbnails.count + 1)];
  [_thumbnails addObject:thumbnail];
  [_pages addSubview:thumbnail];
  _shareButton.enabled = YES;
  [self setNeedsLayout];
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const CGFloat pagesHeight = self.bounds.size.height - SPACING - BUTTON_HEIGHT;
  _pages.frame       = CGRectMake(0, 0, self.bounds.size.width, pagesHeight);
  _shareButton.frame = CGRectMake(0, pagesHeight + SPACING, self.bounds.size.width, BUTTON_HEIGHT);
  CGFloat x = 0;
  for (UIImageView* thumbnail in _thumbnails) {
    const CGSize  size  = thumbnail.image.size;
    const CGFloat width = size.height > 0 ? pagesHeight * size.width / size.height : 0;
    thumbnail.frame = CGRectMake(x, 0, width, pagesHeight);
    x += width + SPACING;
  }
  _pages.contentSize = CGSizeMake(x, pagesHeight);
}

- (NSArray*)sharedItems {
  NSURL* file = [NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingPathComponent:_pdfName]];
  [self.pdfProvider() writeToURL:file atomically:YES];
  return @[ file ];
}

- (void)sharePDF {
  UIActivityViewController* share = [[UIActivityViewController alloc] initWithActivityItems:[self sharedItems] applicationActivities:nil];
  share.popoverPresentationController.sourceView = _shareButton;
  share.popoverPresentationController.sourceRect = _shareButton.bounds;
  UIViewController* presenter = self.window.rootViewController;
  while (presenter.presentedViewController != nil) {
    presenter = presenter.presentedViewController;
  }
  [presenter presentViewController:share animated:YES completion:nil];
}

@end
