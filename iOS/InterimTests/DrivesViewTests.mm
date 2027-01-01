#import "DrivesView.h"

#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import <XCTest/XCTest.h>

#include "RunJSON.hpp"

static const CGFloat WIDTH        = 377;
static const CGFloat NARROW_WIDTH = 351;

@interface DrivesRecorder : NSObject <DrivesViewDelegate>

@property(nonatomic, readonly) NSURL*    chosen;
@property(nonatomic, readonly) NSInteger drive;
@property(nonatomic, readonly) NSInteger starts;

@end

@implementation DrivesRecorder

- (void)drives:(DrivesView*)drives didChoose:(NSURL*)file forDrive:(NSInteger)drive {
  _chosen = file;
  _drive  = drive;
}

- (NSData*)drives:(DrivesView*)drives packOfDrive:(NSInteger)drive {
  return [[NSString stringWithFormat:@"the pack of drive %ld", (long) drive] dataUsingEncoding:NSUTF8StringEncoding];
}

- (void)drivesDidAskToStartFromThePack:(DrivesView*)drives {
  _starts++;
}

@end

@interface DrivesViewTests : XCTestCase
@end

@implementation DrivesViewTests {
  DrivesView*     _drives;
  DrivesRecorder* _recorder;
}

- (void)setUp {
  _recorder        = [[DrivesRecorder alloc] init];
  _drives          = [[DrivesView alloc] initWithRun:RunJSON::read("games.json", R"json({"drive0": "contralto2/Disks/games.dsk"})json")];
  _drives.delegate = _recorder;
  [self fitIn:WIDTH];
}

- (void)fitIn:(CGFloat)width {
  _drives.frame = CGRectMake(0, 0, width, [_drives sizeThatFits:CGSizeMake(width, CGFLOAT_MAX)].height);
  [_drives layoutIfNeeded];
}

- (void)testShowsThePackOfEachDriveWithDownloadForTheOneThatHoldsOne {
  XCTAssertEqualObjects(_drives.packLabels[0].text, @"games.dsk");
  XCTAssertEqualObjects(_drives.packLabels[1].text, @"none");
  XCTAssertFalse(_drives.changeButtons[0].hidden);
  XCTAssertFalse(_drives.changeButtons[1].hidden);
  XCTAssertFalse(_drives.downloadButtons[0].hidden);
  XCTAssertTrue(_drives.downloadButtons[1].hidden);
  XCTAssertTrue(_drives.startButton.hidden);
}

- (void)testOffersToStartFromThePackOfDrive0OnceItChanges {
  [_drives showPack:@"blank.dsk44" fromFilesInDrive:1];
  XCTAssertEqualObjects(_drives.packLabels[1].text, @"blank.dsk44 (from Files)");
  XCTAssertFalse(_drives.downloadButtons[1].hidden);
  XCTAssertTrue(_drives.startButton.hidden);
  [_drives showPack:@"damaged.dsk" fromFilesInDrive:0];
  XCTAssertEqualObjects(_drives.packLabels[0].text, @"damaged.dsk (from Files)");
  XCTAssertFalse(_drives.startButton.hidden);
  [_drives.startButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  XCTAssertEqual(_recorder.starts, 1);
}

- (void)testGivesTheFileChosenForTheDriveWhoseChangeWasTapped {
  NSURL* const file = [NSURL fileURLWithPath:@"/damaged.dsk"];
  [_drives.changeButtons[1] sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
  [(id<UIDocumentPickerDelegate>) _drives documentPicker:[[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[ UTTypeItem ]] didPickDocumentsAtURLs:@[ file ]];
  XCTAssertEqualObjects(_recorder.chosen, file);
  XCTAssertEqual(_recorder.drive, 1);
}

- (void)testWritesThePackOfADriveInAFileOfItsName {
  NSURL* const file = [_drives fileOfThePackOfDrive:0];
  XCTAssertEqualObjects(file.lastPathComponent, @"games.dsk");
  XCTAssertEqualObjects([NSString stringWithContentsOfURL:file encoding:NSUTF8StringEncoding error:nil], @"the pack of drive 0");
}

- (void)testKeepsItsThreeButtonsInTheCardOfTheNarrowestPhone {
  [_drives showPack:@"damaged.dsk" fromFilesInDrive:0];
  [self fitIn:NARROW_WIDTH];
  XCTAssertLessThan(CGRectGetMaxX(_drives.changeButtons[0].frame), CGRectGetMinX(_drives.downloadButtons[0].frame));
  XCTAssertLessThan(CGRectGetMaxX(_drives.downloadButtons[0].frame), CGRectGetMinX(_drives.startButton.frame));
  XCTAssertLessThanOrEqual(CGRectGetMaxX(_drives.startButton.frame), NARROW_WIDTH);
}

@end
