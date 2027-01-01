#import "DrivesView.h"

#import "PageGeometry.hpp"
#import "PressedLook.h"
#import "RoomPalette.h"
#import "ShareSheet.h"

#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

#include "Run.hpp"
#include "panels/DrivesLayout.hpp"
#include "panels/InfoText.hpp"

static const NSInteger BOOT_DRIVE     = 0;
static const CGFloat   TEXT_SIZE      = 14;
static const CGFloat   NOTE_SIZE      = 12;
static const CGFloat   BUTTON_RADIUS  = 9;
static const CGFloat   BUTTON_PADDING = 14;
static const CGFloat   BUTTON_BORDER  = 1;
static NSString* const FROM_FILES     = @"%@ (from Files)";
static NSString* const NOTE           = @"The Alto goes on running when a pack changes. What it wrote on the one that comes out is lost, unless you download it first.";

static NSString* stringOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@interface DrivesView () <UIDocumentPickerDelegate>
@end

@implementation DrivesView {
  NSArray<UILabel*>*         _labels;
  NSMutableArray<NSString*>* _names;
  UILabel*                   _note;
  NSInteger                  _changing;
}

- (instancetype)initWithRun:(const Run&)run {
  self = [super initWithFrame:CGRectZero];
  if (self) {
    _names              = [NSMutableArray arrayWithObjects:[DrivesView nameOf:run.drive0()], [DrivesView nameOf:run.drive1()], nil];
    _labels             = @[ [DrivesView labelWith:@"Drive 0" size:TEXT_SIZE color:RoomPalette.secondaryText], [DrivesView labelWith:@"Drive 1" size:TEXT_SIZE color:RoomPalette.secondaryText] ];
    _packLabels         = @[ [DrivesView labelWith:stringOf(InfoText::packIn(run.drive0())) size:TEXT_SIZE color:UIColor.whiteColor], [DrivesView labelWith:stringOf(InfoText::packIn(run.drive1())) size:TEXT_SIZE color:UIColor.whiteColor] ];
    _changeButtons      = @[ [self changeButtonOf:0], [self changeButtonOf:1] ];
    _downloadButtons    = @[ [self downloadButtonOf:0], [self downloadButtonOf:1] ];
    _startButton        = [self buttonTitled:@"Start from it" action:@selector(startTapped) drive:BOOT_DRIVE];
    _note               = [DrivesView labelWith:NOTE size:NOTE_SIZE color:RoomPalette.secondaryText];
    _note.numberOfLines = 0;
    _startButton.hidden = YES;
    for (NSArray<UIView*>* pieces in @[ _labels, _packLabels, _changeButtons, _downloadButtons, @[ _startButton, _note ] ]) {
      for (UIView* piece in pieces) {
        [self addSubview:piece];
      }
    }
  }
  return self;
}

+ (NSString*)nameOf:(const std::string&)pack {
  return stringOf(pack).lastPathComponent;
}

+ (UILabel*)labelWith:(NSString*)text size:(CGFloat)size color:(UIColor*)color {
  UILabel* label = [[UILabel alloc] initWithFrame:CGRectZero];
  label.text          = text;
  label.font          = [UIFont systemFontOfSize:size];
  label.textColor     = color;
  label.lineBreakMode = NSLineBreakByTruncatingMiddle;
  return label;
}

- (UIButton*)changeButtonOf:(NSInteger)drive {
  UIButton* button = [self buttonTitled:@"Change…" action:@selector(changeTapped:) drive:drive];
  button.accessibilityLabel = [NSString stringWithFormat:@"Change the pack of drive %ld for one of your files…", (long) drive];
  return button;
}

- (UIButton*)downloadButtonOf:(NSInteger)drive {
  UIButton* button = [self buttonTitled:@"Download" action:@selector(downloadTapped:) drive:drive];
  button.accessibilityLabel = [NSString stringWithFormat:@"Download the pack of drive %ld", (long) drive];
  button.hidden             = _names[(NSUInteger) drive].length == 0;
  return button;
}

- (UIButton*)buttonTitled:(NSString*)title action:(SEL)action drive:(NSInteger)drive {
  UIButton* button = [UIButton buttonWithConfiguration:[DrivesView configurationTitled:title] primaryAction:nil];
  button.tag = drive;
  [button addTarget:self action:action forControlEvents:UIControlEventPrimaryActionTriggered];
  [PressedLook follow:button];
  return button;
}

+ (UIButtonConfiguration*)configurationTitled:(NSString*)title {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  NSDictionary*          attributes    = @{ NSFontAttributeName : [UIFont systemFontOfSize:TEXT_SIZE weight:UIFontWeightMedium] };
  configuration.attributedTitle            = [[NSAttributedString alloc] initWithString:title attributes:attributes];
  configuration.baseForegroundColor        = UIColor.whiteColor;
  configuration.contentInsets              = NSDirectionalEdgeInsetsMake(0, BUTTON_PADDING, 0, BUTTON_PADDING);
  configuration.cornerStyle                = UIButtonConfigurationCornerStyleFixed;
  configuration.background.cornerRadius    = BUTTON_RADIUS;
  configuration.background.backgroundColor = RoomPalette.button;
  configuration.background.strokeColor     = RoomPalette.buttonBorder;
  configuration.background.strokeWidth     = BUTTON_BORDER;
  return configuration;
}

- (void)showPack:(NSString*)name fromFilesInDrive:(NSInteger)drive {
  const NSUInteger place = (NSUInteger) drive;
  _names[place]                  = name;
  _packLabels[place].text        = [NSString stringWithFormat:FROM_FILES, name];
  _downloadButtons[place].hidden = NO;
  if (drive == BOOT_DRIVE) {
    _startButton.hidden = NO;
  }
  [self setNeedsLayout];
}

- (void)changeTapped:(UIButton*)button {
  UIDocumentPickerViewController* picker = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[ UTTypeItem ]];
  _changing       = button.tag;
  picker.delegate = self;
  [ShareSheet present:picker over:self];
}

- (void)documentPicker:(UIDocumentPickerViewController*)picker didPickDocumentsAtURLs:(NSArray<NSURL*>*)files {
  __weak DrivesView* weakSelf = self;
  NSURL* const       file     = files.firstObject;
  if (picker.presentingViewController == nil) {
    [self change:file];
    return;
  }
  [picker dismissViewControllerAnimated:YES completion:^{
    [weakSelf change:file];
  }];
}

- (void)change:(NSURL*)file {
  [self.delegate drives:self didChoose:file forDrive:_changing];
}

- (void)downloadTapped:(UIButton*)button {
  [ShareSheet present:[[UIDocumentPickerViewController alloc] initForExportingURLs:@[ [self fileOfThePackOfDrive:button.tag] ] asCopy:YES] over:self];
}

- (NSURL*)fileOfThePackOfDrive:(NSInteger)drive {
  return [ShareSheet write:[self.delegate drives:self packOfDrive:drive] named:_names[(NSUInteger) drive]];
}

- (void)startTapped {
  [self.delegate drivesDidAskToStartFromThePack:self];
}

- (DrivesLayout)layoutIn:(CGFloat)width {
  return DrivesLayout(width, ceil([_note sizeThatFits:CGSizeMake(DrivesLayout::textWidthIn(width), CGFLOAT_MAX)].height));
}

- (CGSize)sizeThatFits:(CGSize)size {
  return CGSizeMake(size.width, [self layoutIn:size.width].height());
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const DrivesLayout layout = [self layoutIn:self.bounds.size.width];
  for (NSUInteger drive = 0; drive < _packLabels.count; drive++) {
    _labels[drive].frame     = PageGeometry::cgRectOf(layout.labelFrame((int) drive));
    _packLabels[drive].frame = PageGeometry::cgRectOf(layout.packFrame((int) drive));
    [self placeTheButtonsOf:(int) drive by:layout];
  }
  _note.frame = PageGeometry::cgRectOf(layout.noteFrame());
}

- (void)placeTheButtonsOf:(int)drive by:(const DrivesLayout&)layout {
  const PageRect change   = layout.firstButtonFrame(drive, [DrivesView widthOf:_changeButtons[(NSUInteger) drive]]);
  const PageRect download = layout.buttonFrameAfter(change, [DrivesView widthOf:_downloadButtons[(NSUInteger) drive]]);
  _changeButtons[(NSUInteger) drive].frame   = PageGeometry::cgRectOf(change);
  _downloadButtons[(NSUInteger) drive].frame = PageGeometry::cgRectOf(download);
  if (drive == BOOT_DRIVE) {
    _startButton.frame = PageGeometry::cgRectOf(layout.buttonFrameAfter(download, [DrivesView widthOf:_startButton]));
  }
}

+ (CGFloat)widthOf:(UIButton*)button {
  return ceil([button sizeThatFits:CGSizeZero].width);
}

@end
