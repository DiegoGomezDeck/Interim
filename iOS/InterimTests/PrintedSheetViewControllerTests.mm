#import "PrintedSheetViewController.h"

#import <XCTest/XCTest.h>

static const CGRect  UPRIGHT_PAGE   = { { 0, 0 }, { 834, 1194 } };
static const CGRect  WIDE_PAGE      = { { 0, 0 }, { 1194, 834 } };
static const CGSize  SHEET          = { 3500, 4096 };
static const CGFloat PLACE_ACCURACY = 0.01;

@interface PrintedSheetViewControllerTests : XCTestCase
@end

@implementation PrintedSheetViewControllerTests {
  UIImage*                    _sheet;
  PrintedSheetViewController* _controller;
}

- (void)setUp {
  UIGraphicsImageRendererFormat* format = [UIGraphicsImageRendererFormat defaultFormat];
  format.scale = 1;
  _sheet       = [[[UIGraphicsImageRenderer alloc] initWithSize:SHEET format:format] imageWithActions:^(UIGraphicsImageRendererContext* context) {
  }];
  _controller  = [[PrintedSheetViewController alloc] initWithSheet:_sheet title:@"Page 1"];
  [self layOutThePage:UPRIGHT_PAGE];
}

- (void)testShowsTheWholeSheetNotItsThumbnailOverTheWholeScreen {
  XCTAssertEqual(_controller.sheetView.image, _sheet);
  XCTAssertEqualObjects(_controller.sheetView.accessibilityLabel, @"Page 1");
  XCTAssertEqual(_controller.modalPresentationStyle, UIModalPresentationFullScreen);
}

- (void)testFitsTheSheetInThePageInItsShape {
  [self assertTheSheetMeasures:CGSizeMake(834, 834 * 4096.0 / 3500)];
}

- (void)testFitsTheSheetAgainWhenThePageTurns {
  _controller.pageView.zoomScale = 2;
  [self layOutThePage:WIDE_PAGE];
  XCTAssertEqual(_controller.pageView.zoomScale, 1);
  [self assertTheSheetMeasures:CGSizeMake(834 * 3500.0 / 4096, 834)];
}

- (void)testPutsTheSheetInTheMiddleOfThePage {
  [self layOutThePage:WIDE_PAGE];
  XCTAssertEqualWithAccuracy(_controller.pageView.contentInset.left, (1194 - 834 * 3500.0 / 4096) / 2, PLACE_ACCURACY);
  XCTAssertEqualWithAccuracy(_controller.pageView.contentInset.top, 0, PLACE_ACCURACY);
}

- (void)testZoomsWithTwoFingersUntilADotOfTheDoverIsAPoint {
  XCTAssertEqual([_controller.pageView.delegate viewForZoomingInScrollView:_controller.pageView], _controller.sheetView);
  XCTAssertEqual(_controller.pageView.minimumZoomScale, 1);
  XCTAssertEqualWithAccuracy(_controller.pageView.maximumZoomScale, 3500.0 / 834, PLACE_ACCURACY);
}

- (void)testKeepsItsCloseButtonAtTheTopRightOverTheSheet {
  XCTAssertEqual(_controller.view.subviews.lastObject, _controller.closeButton);
  XCTAssertEqualWithAccuracy(CGRectGetMaxX(_controller.closeButton.frame), 834, PLACE_ACCURACY);
  XCTAssertEqualWithAccuracy(CGRectGetMinY(_controller.closeButton.frame), 0, PLACE_ACCURACY);
}

- (void)testClosesWithItsButton {
  UIWindow* window          = [[UIWindow alloc] initWithWindowScene:(UIWindowScene*) UIApplication.sharedApplication.connectedScenes.anyObject];
  window.rootViewController = [[UIViewController alloc] init];
  window.hidden             = NO;
  XCTestExpectation* shown  = [self expectationWithDescription:@"shown"];
  [window.rootViewController presentViewController:_controller animated:NO completion:^{
    [shown fulfill];
  }];
  [self waitForExpectations:@[ shown ] timeout:10];
  [_controller.closeButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTNSPredicateExpectation* closed = [[XCTNSPredicateExpectation alloc] initWithPredicate:[NSPredicate predicateWithFormat:@"presentedViewController == nil"] object:window.rootViewController];
  [self waitForExpectations:@[ closed ] timeout:10];
}

- (void)layOutThePage:(CGRect)page {
  _controller.view.frame = page;
  [_controller.view setNeedsLayout];
  [_controller.view layoutIfNeeded];
}

- (void)assertTheSheetMeasures:(CGSize)size {
  XCTAssertEqualWithAccuracy(_controller.sheetView.frame.size.width, size.width, PLACE_ACCURACY);
  XCTAssertEqualWithAccuracy(_controller.sheetView.frame.size.height, size.height, PLACE_ACCURACY);
}

@end
