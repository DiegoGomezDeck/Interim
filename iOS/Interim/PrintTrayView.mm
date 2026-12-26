#import "PrintTrayView.h"

#import "ShareSheet.h"

#import <QuickLook/QuickLook.h>

#include "Run.hpp"

static const CGFloat SPACING          = 8;
static const CGFloat COUNT_HEIGHT     = 20;
static const CGFloat COUNT_SIZE       = 13;
static const CGFloat COUNT_ALPHA      = 0.7;
static const CGFloat BUTTON_HEIGHT    = 44;
static const CGFloat THUMBNAIL_PIXELS = 444;

@interface PrintTrayView () <QLPreviewControllerDataSource>
@end

@implementation PrintTrayView {
  NSString*                     _pdfName;
  BOOL                          _lastSheetOnTop;
  UIScrollView*                 _pages;
  NSMutableArray<UIImageView*>* _thumbnails;
  NSURL*                        _openedPDF;
}

+ (instancetype)trayOf:(const Run&)run {
  if (!run.prints()) {
    return nil;
  }
  NSString* name = [NSString stringWithUTF8String:run.file().c_str()];
  return [[PrintTrayView alloc] initWithPDFName:[name.stringByDeletingPathExtension stringByAppendingPathExtension:@"pdf"] lastSheetOnTop:run.lastSheetOnTop()];
}

- (instancetype)initWithPDFName:(NSString*)pdfName lastSheetOnTop:(BOOL)lastSheetOnTop {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _pdfName             = [pdfName copy];
    _lastSheetOnTop      = lastSheetOnTop;
    _pages               = [[UIScrollView alloc] initWithFrame:CGRectZero];
    _thumbnails          = [NSMutableArray array];
    _countLabel          = [[UILabel alloc] initWithFrame:CGRectZero];
    _shareButton         = [UIButton buttonWithType:UIButtonTypeSystem];
    _shareButton.enabled = NO;
    [_shareButton setTitle:@"Share PDF" forState:UIControlStateNormal];
    [_shareButton addTarget:self action:@selector(sharePDF) forControlEvents:UIControlEventPrimaryActionTriggered];
    _pages.accessibilityLabel = @"Printer";
    _countLabel.font          = [UIFont systemFontOfSize:COUNT_SIZE];
    _countLabel.textColor     = [UIColor colorWithWhite:1 alpha:COUNT_ALPHA];
    [self showTheCount];
    [self addSubview:_pages];
    [self addSubview:_countLabel];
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
  [PrintTrayView makeAButtonOf:thumbnail];
  [thumbnail addGestureRecognizer:[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(openPDF)]];
  [_thumbnails insertObject:thumbnail atIndex:_lastSheetOnTop ? 0 : _thumbnails.count];
  [self numberThePages];
  [_pages addSubview:thumbnail];
  _shareButton.enabled = YES;
  [self showTheCount];
  [self setNeedsLayout];
}

- (void)showTheCount {
  const NSUInteger sheets = _thumbnails.count;
  _countLabel.text        = sheets == 0 ? @"No sheets yet" : sheets == 1 ? @"1 sheet" : [NSString stringWithFormat:@"%lu sheets", (unsigned long) sheets];
}

- (void)numberThePages {
  NSUInteger page = 0;
  for (UIImageView* thumbnail in _thumbnails) {
    page++;
    thumbnail.accessibilityLabel = [NSString stringWithFormat:@"Page %lu", (unsigned long) page];
  }
}

+ (void)makeAButtonOf:(UIImageView*)thumbnail {
  thumbnail.userInteractionEnabled = YES;
  thumbnail.isAccessibilityElement = YES;
  thumbnail.accessibilityTraits    = UIAccessibilityTraitImage | UIAccessibilityTraitButton;
}

- (void)openPDF {
  QLPreviewController* viewer = [[QLPreviewController alloc] init];
  _openedPDF                  = [self writePDF];
  viewer.dataSource           = self;
  [ShareSheet present:viewer over:self];
}

- (NSInteger)numberOfPreviewItemsInPreviewController:(QLPreviewController*)viewer {
  return 1;
}

- (id<QLPreviewItem>)previewController:(QLPreviewController*)viewer previewItemAtIndex:(NSInteger)index {
  return _openedPDF;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const CGFloat pagesHeight = self.bounds.size.height - COUNT_HEIGHT - SPACING - BUTTON_HEIGHT;
  _countLabel.frame  = CGRectMake(0, 0, self.bounds.size.width, COUNT_HEIGHT);
  _pages.frame       = CGRectMake(0, COUNT_HEIGHT, self.bounds.size.width, pagesHeight);
  _shareButton.frame = CGRectMake(0, COUNT_HEIGHT + pagesHeight + SPACING, self.bounds.size.width, BUTTON_HEIGHT);
  CGFloat x = 0;
  for (UIImageView* thumbnail in _thumbnails) {
    const CGSize  size  = thumbnail.image.size;
    const CGFloat width = size.height > 0 ? pagesHeight * size.width / size.height : 0;
    thumbnail.frame = CGRectMake(x, 0, width, pagesHeight);
    x += width + SPACING;
  }
  _pages.contentSize = CGSizeMake(x, pagesHeight);
}

- (NSURL*)writePDF {
  return [ShareSheet write:self.pdfProvider() named:_pdfName];
}

- (NSArray*)sharedItems {
  return @[ [self writePDF] ];
}

- (void)sharePDF {
  [ShareSheet share:[self sharedItems] from:_shareButton];
}

@end
