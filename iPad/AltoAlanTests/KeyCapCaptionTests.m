#import "KeyCapCaption.h"

#import <XCTest/XCTest.h>

@interface KeyCapCaptionTests : XCTestCase
@end

@implementation KeyCapCaptionTests {
  NSAttributedString* _caption;
}

- (void)setUp {
  _caption = [KeyCapCaption captionWithTitle:@"Abort" detail:@"left ⇧ + SWAT" color:UIColor.systemRedColor detailColor:UIColor.systemGrayColor];
}

- (void)testPutsTheDetailInALineUnderTheTitle {
  XCTAssertEqualObjects(_caption.string, @"Abort\nleft ⇧ + SWAT");
}

- (void)testDrawsTheTitleInBoldInItsColorAndTheDetailSmallerInAnother {
  UIFont* title  = [_caption attribute:NSFontAttributeName atIndex:0 effectiveRange:nil];
  UIFont* detail = [_caption attribute:NSFontAttributeName atIndex:_caption.string.length - 1 effectiveRange:nil];
  XCTAssertEqualObjects(title, [UIFont boldSystemFontOfSize:13]);
  XCTAssertLessThan(detail.pointSize, title.pointSize);
  XCTAssertEqualObjects([_caption attribute:NSForegroundColorAttributeName atIndex:0 effectiveRange:nil], UIColor.systemRedColor);
  XCTAssertEqualObjects([_caption attribute:NSForegroundColorAttributeName atIndex:_caption.string.length - 1 effectiveRange:nil], UIColor.systemGrayColor);
}

@end
