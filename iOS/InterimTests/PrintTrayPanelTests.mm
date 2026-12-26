#import "PrintTrayView.h"
#import "PrintedPageImage.hpp"
#import "TestRuns.hpp"

#import <QuickLook/QuickLook.h>
#import <XCTest/XCTest.h>

#include "dover/PrintedPage.hpp"
#include "printing/PrintedPagesPDF.hpp"

#include <memory>
#include <vector>

static const CGRect PRINTER                    = { { 0, 0 }, { 160, 200 } };
static const CGRect PRINTER_OF_THE_CARD        = { { 0, 0 }, { 262, 200 } };
static const size_t PIXELS_OF_THE_TALLEST_TRAY = 3 * 200;

static const NSTimeInterval OPENING_SECONDS = 20;
static const NSTimeInterval POLL_SECONDS    = 0.05;

static std::unique_ptr<PrintedPage> sheetWithItsFirstBitInked() {
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  page->setBitsPerInch(384);
  page->setWord(0, 0, 0100000);
  return page;
}

static NSData* pdfOfTheSheetWithItsFirstBitInked() {
  const std::vector<unsigned char> pdf = PrintedPagesPDF::encode({ sheetWithItsFirstBitInked().get() });
  return [NSData dataWithBytes:pdf.data() length:pdf.size()];
}

static UIImage* blankSheet() {
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  return PrintedPageImage::of(*page);
}

static UIImage* sheetPainted(UIColor* color) {
  UIGraphicsImageRendererFormat* format = [UIGraphicsImageRendererFormat defaultFormat];
  const CGSize                   size   = blankSheet().size;
  format.scale = 1;
  return [[[UIGraphicsImageRenderer alloc] initWithSize:size format:format] imageWithActions:^(UIGraphicsImageRendererContext* context) {
    [color setFill];
    [context fillRect:CGRectMake(0, 0, size.width, size.height)];
  }];
}

static NSArray<NSNumber*>* grayAt(UIImage* image, size_t x, size_t y) {
  unsigned char   pixel  = 0x80;
  CGColorSpaceRef gray   = CGColorSpaceCreateDeviceGray();
  CGContextRef    bitmap = CGBitmapContextCreate(&pixel, 1, 1, 8, 1, gray, (CGBitmapInfo) kCGImageAlphaNone);
  CGContextDrawImage(bitmap, CGRectMake(-(CGFloat) x, -(CGFloat) (CGImageGetHeight(image.CGImage) - 1 - y), (CGFloat) CGImageGetWidth(image.CGImage), (CGFloat) CGImageGetHeight(image.CGImage)), image.CGImage);
  CGContextRelease(bitmap);
  CGColorSpaceRelease(gray);
  return @[ @(pixel) ];
}

@interface PrintTrayPanelTests : XCTestCase
@end

@implementation PrintTrayPanelTests {
  PrintTrayView* _view;
}

- (void)setUp {
  _view       = [[PrintTrayView alloc] initWithPDFName:@"spruce-print.pdf" lastSheetOnTop:NO];
  _view.frame = PRINTER;
}

- (void)testStandsTheSheetUpInItsImageWithTheFirstBitOfTheFirstScanLineAtTheBottomLeft {
  UIImage* image = PrintedPageImage::of(*sheetWithItsFirstBitInked());
  XCTAssertEqual(CGImageGetWidth(image.CGImage), (size_t) 3500);
  XCTAssertEqual(CGImageGetHeight(image.CGImage), (size_t) 4096);
  XCTAssertEqualObjects(grayAt(image, 0, 4095), @[ @0 ]);
  XCTAssertEqualObjects(grayAt(image, 1, 4095), @[ @255 ]);
  XCTAssertEqualObjects(grayAt(image, 0, 4094), @[ @255 ]);
}

- (void)testShowsAThumbnailOfEachPagePrintedInOrder {
  [_view addPage:sheetPainted(UIColor.blackColor)];
  [_view addPage:blankSheet()];
  [_view layoutIfNeeded];
  XCTAssertEqual(_view.pageImages.count, (NSUInteger) 2);
  XCTAssertEqualObjects(grayAt(_view.pageImages[0], 10, 10), @[ @0 ]);
  XCTAssertEqualObjects(grayAt(_view.pageImages[1], 10, 10), @[ @255 ]);
}

- (void)testPutsEachSheetOfADoverWhichPrintsTheLastPageFirstBeforeTheOthers {
  PrintTrayView* tray = [PrintTrayView trayOf:TestRuns::printing()];
  tray.frame          = PRINTER_OF_THE_CARD;
  [tray addPage:sheetPainted(UIColor.blackColor)];
  [tray addPage:blankSheet()];
  [tray layoutIfNeeded];
  XCTAssertEqualObjects(grayAt(tray.pageImages[0], 10, 10), @[ @255 ]);
  XCTAssertEqualObjects(grayAt(tray.pageImages[1], 10, 10), @[ @0 ]);
  UIView* first  = [self thumbnailOfPage:@"Page 1" in:tray];
  UIView* second = [self thumbnailOfPage:@"Page 2" in:tray];
  XCTAssertEqual(CGRectGetMinX(first.frame), 0);
  XCTAssertGreaterThan(CGRectGetMinX(second.frame), CGRectGetMaxX(first.frame));
}

- (void)testPutsEachSheetOfAHyTypeAfterTheOthers {
  PrintTrayView* tray = [PrintTrayView trayOf:TestRuns::printingOnHyType()];
  [tray addPage:sheetPainted(UIColor.blackColor)];
  [tray addPage:blankSheet()];
  XCTAssertEqualObjects(grayAt(tray.pageImages[0], 10, 10), @[ @0 ]);
  XCTAssertEqualObjects(grayAt(tray.pageImages[1], 10, 10), @[ @255 ]);
}

- (void)testKeepsOfEachPageAThumbnailNoTallerThanTheTrayInTheShapeOfTheSheet {
  [_view addPage:blankSheet()];
  UIImage* thumbnail = _view.pageImages.firstObject;
  XCTAssertLessThanOrEqual(CGImageGetHeight(thumbnail.CGImage), PIXELS_OF_THE_TALLEST_TRAY);
  XCTAssertEqualWithAccuracy(thumbnail.size.width / thumbnail.size.height, 3500.0 / 4096, 0.01);
}

- (void)testOpensThePDFOfThePagesPrintedInQuickLook {
  UIWindow* window          = [[UIWindow alloc] initWithWindowScene:(UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject];
  window.rootViewController = [[UIViewController alloc] init];
  window.hidden             = NO;
  [window.rootViewController.view addSubview:_view];
  _view.pdfProvider = ^NSData* {
    return pdfOfTheSheetWithItsFirstBitInked();
  };
  [_view addPage:blankSheet()];
  [_view openPDF];
  QLPreviewController* opened = (QLPreviewController*) [self controllerShownOver:window.rootViewController];
  XCTAssertTrue([opened isKindOfClass:QLPreviewController.class]);
  XCTAssertEqual([opened.dataSource numberOfPreviewItemsInPreviewController:opened], 1);
  NSURL* file = [opened.dataSource previewController:opened previewItemAtIndex:0].previewItemURL;
  XCTAssertEqualObjects(file.lastPathComponent, @"spruce-print.pdf");
  XCTAssertEqualObjects([NSData dataWithContentsOfURL:file], pdfOfTheSheetWithItsFirstBitInked());
  window.hidden = YES;
}

- (UIViewController*)controllerShownOver:(UIViewController*)presenter {
  NSDate* const giveUp = [NSDate dateWithTimeIntervalSinceNow:OPENING_SECONDS];
  while (presenter.presentedViewController.viewIfLoaded.window == nil && giveUp.timeIntervalSinceNow > 0) {
    [NSRunLoop.mainRunLoop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:POLL_SECONDS]];
  }
  XCTAssertNotNil(presenter.presentedViewController.viewIfLoaded.window);
  return presenter.presentedViewController;
}

- (void)testSaysHowManySheetsThereAre {
  XCTAssertEqualObjects(_view.countLabel.text, @"No sheets yet");
  [_view addPage:blankSheet()];
  XCTAssertEqualObjects(_view.countLabel.text, @"1 sheet");
  [_view addPage:blankSheet()];
  XCTAssertEqualObjects(_view.countLabel.text, @"2 sheets");
}

- (void)testLetsTheThirdSheetPeekInTheStripOfTheCard {
  _view.frame = PRINTER_OF_THE_CARD;
  for (int page = 0; page < 3; page++) {
    [_view addPage:blankSheet()];
  }
  [_view layoutIfNeeded];
  const CGRect second = [self frameInTheTrayOfPage:@"Page 2"];
  const CGRect third  = [self frameInTheTrayOfPage:@"Page 3"];
  XCTAssertLessThan(CGRectGetMaxX(second), CGRectGetMaxX(PRINTER_OF_THE_CARD));
  XCTAssertLessThan(CGRectGetMinX(third), CGRectGetMaxX(PRINTER_OF_THE_CARD) - CGRectGetWidth(third) / 5);
  XCTAssertGreaterThan(CGRectGetMaxX(third), CGRectGetMaxX(PRINTER_OF_THE_CARD));
  XCTAssertGreaterThanOrEqual(CGRectGetMinY(third), CGRectGetMaxY(_view.countLabel.frame));
}

- (CGRect)frameInTheTrayOfPage:(NSString*)title {
  UIView* thumbnail = [self thumbnailOfPage:title in:_view];
  return [thumbnail convertRect:thumbnail.bounds toView:_view];
}

- (void)testListensToATapOnEachThumbnail {
  [_view addPage:blankSheet()];
  UIView* thumbnail = [self thumbnailOfPage:@"Page 1" in:_view];
  XCTAssertTrue(thumbnail.userInteractionEnabled);
  XCTAssertTrue([thumbnail.gestureRecognizers.firstObject isKindOfClass:UITapGestureRecognizer.class]);
  XCTAssertTrue((thumbnail.accessibilityTraits & UIAccessibilityTraitButton) != 0);
}

- (UIView*)thumbnailOfPage:(NSString*)title in:(PrintTrayView*)tray {
  for (UIView* thumbnail in tray.subviews.firstObject.subviews) {
    if ([thumbnail.accessibilityLabel isEqualToString:title]) {
      return thumbnail;
    }
  }
  return nil;
}

- (void)testSharesThePagesPrintedAsAPDFFileNamedAfterTheRun {
  _view.pdfProvider = ^NSData* {
    return pdfOfTheSheetWithItsFirstBitInked();
  };
  NSArray* items = [_view sharedItems];
  XCTAssertEqual(items.count, (NSUInteger) 1);
  NSURL*  file = items.firstObject;
  NSData* pdf  = [NSData dataWithContentsOfURL:file];
  XCTAssertEqualObjects(file.lastPathComponent, @"spruce-print.pdf");
  XCTAssertEqualObjects([[NSString alloc] initWithData:[pdf subdataWithRange:NSMakeRange(0, 5)] encoding:NSASCIIStringEncoding], @"%PDF-");
}

- (void)testNamesThePDFOfAnAltoWithAPrinterAfterItsRunAndIsNotThereWithoutOne {
  PrintTrayView* tray = [PrintTrayView trayOf:TestRuns::printing()];
  tray.pdfProvider    = ^NSData* {
    return [NSData data];
  };
  XCTAssertEqualObjects(((NSURL*) [tray sharedItems].firstObject).lastPathComponent, @"spruce-print.pdf");
  XCTAssertNil([PrintTrayView trayOf:TestRuns::blank()]);
}

- (void)testIsThereForAnAltoWithAHyTypePrinterToo {
  XCTAssertNotNil([PrintTrayView trayOf:TestRuns::printingOnHyType()]);
}

- (void)testOffersToShareThePDFOnlyOnceAPageIsPrinted {
  XCTAssertFalse(_view.shareButton.enabled);
  [_view addPage:blankSheet()];
  XCTAssertTrue(_view.shareButton.enabled);
  XCTAssertEqualObjects([_view.shareButton titleForState:UIControlStateNormal], @"Share PDF");
}

@end
