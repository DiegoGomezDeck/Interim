#import "PrintTrayView.h"

#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RoomPalette.h"
#import "ShareSheet.h"

#import <QuickLook/QuickLook.h>

#include "Run.hpp"
#include "panels/PrintTrayLayout.hpp"
#include "printing/SheetCountText.hpp"

static const CGFloat BUTTON_RADIUS    = 9;
static const CGFloat BUTTON_SIZE      = 14;
static const CGFloat BUTTON_PADDING   = 14;
static const CGFloat BUTTON_BORDER    = 1;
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
    _shareButton         = [UIButton buttonWithConfiguration:[PrintTrayView shareConfiguration] primaryAction:nil];
    _shareButton.enabled = NO;
    [_shareButton addTarget:self action:@selector(sharePDF) forControlEvents:UIControlEventPrimaryActionTriggered];
    [PressedLook follow:_shareButton];
    _pages.accessibilityLabel = @"Printer";
    [self addSubview:_pages];
    [self addSubview:_shareButton];
  }
  return self;
}

+ (UIButtonConfiguration*)shareConfiguration {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  NSDictionary*          attributes    = @{ NSFontAttributeName : [UIFont systemFontOfSize:BUTTON_SIZE weight:UIFontWeightMedium] };
  configuration.attributedTitle            = [[NSAttributedString alloc] initWithString:@"Share PDF" attributes:attributes];
  configuration.baseForegroundColor        = UIColor.whiteColor;
  configuration.contentInsets              = NSDirectionalEdgeInsetsMake(0, BUTTON_PADDING, 0, BUTTON_PADDING);
  configuration.cornerStyle                = UIButtonConfigurationCornerStyleFixed;
  configuration.background.cornerRadius    = BUTTON_RADIUS;
  configuration.background.backgroundColor = RoomPalette.button;
  configuration.background.strokeColor     = RoomPalette.buttonBorder;
  configuration.background.strokeWidth     = BUTTON_BORDER;
  return configuration;
}

- (NSArray<UIImage*>*)pageImages {
  NSMutableArray<UIImage*>* images = [NSMutableArray array];
  for (UIImageView* thumbnail in _thumbnails) {
    [images addObject:thumbnail.image];
  }
  return images;
}

- (NSArray<UIImage*>*)printedImages {
  return _lastSheetOnTop ? self.pageImages.reverseObjectEnumerator.allObjects : self.pageImages;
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
  UIImageView* thumbnail = [[UIImageView alloc] initWithImage:[PrintTrayView thumbnailOf:image]];
  thumbnail.contentMode     = UIViewContentModeScaleAspectFit;
  thumbnail.backgroundColor = UIColor.whiteColor;
  [PrintTrayView makeAButtonOf:thumbnail];
  [thumbnail addGestureRecognizer:[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(sheetTapped:)]];
  [_thumbnails insertObject:thumbnail atIndex:_lastSheetOnTop ? 0 : _thumbnails.count];
  [self numberThePages];
  [_pages addSubview:thumbnail];
  _shareButton.enabled = YES;
  [self setNeedsLayout];
  [self.delegate printTrayDidGetASheet:self];
  if (self.sheetCameOut != nil) {
    self.sheetCameOut();
  }
}

- (NSString*)countText {
  return [NSString stringWithUTF8String:SheetCountText::of((int) _thumbnails.count).c_str()];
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

- (void)sheetTapped:(UITapGestureRecognizer*)tap {
  [[PressedLook over:tap.view] flash];
  [self openPDF];
}

- (void)openPDF {
  QLPreviewController* viewer = [[QLPreviewController alloc] init];
  _openedPDF        = [self writePDF];
  viewer.dataSource = self;
  [ShareSheet present:viewer over:self];
}

- (NSInteger)numberOfPreviewItemsInPreviewController:(QLPreviewController*)viewer {
  return 1;
}

- (id<QLPreviewItem>)previewController:(QLPreviewController*)viewer previewItemAtIndex:(NSInteger)index {
  return _openedPDF;
}

- (CGSize)sizeThatFits:(CGSize)size {
  return CGSizeMake(size.width, PrintTrayLayout::height());
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const PrintTrayLayout layout(self.bounds.size.width);
  _pages.frame       = PageGeometry::cgRectOf(layout.sheetsFrame());
  _shareButton.frame = PageGeometry::cgRectOf(layout.shareFrame([_shareButton sizeThatFits:CGSizeZero].width));
  for (NSUInteger sheet = 0; sheet < _thumbnails.count; sheet++) {
    const CGSize size = _thumbnails[sheet].image.size;
    _thumbnails[sheet].frame = PageGeometry::cgRectOf(layout.sheetFrame((int) sheet, size.width / size.height));
  }
  _pages.contentSize = CGSizeMake(CGRectGetMaxX(_thumbnails.lastObject.frame), _pages.bounds.size.height);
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
