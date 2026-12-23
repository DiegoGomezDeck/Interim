#import "SaveSnapshotAlert.h"

static NSString* const TITLE           = @"Save a snapshot";
static NSString* const ASKED           = @"Everything here as it was when you tapped Save, disks included. You can start from it the next time you open this.";
static NSString* const SAVE            = @"Save";
static NSString* const CANCEL          = @"Cancel";
static NSString* const PROPOSAL_FORMAT = @"yyyy-MM-dd HH.mm";
static NSString* const FIXED_LOCALE    = @"en_US_POSIX";

@implementation SaveSnapshotAlert {
  __weak id<SaveSnapshotAlertListener> _listener;
}

+ (NSString*)proposalOf:(NSString*)demo at:(NSDate*)date {
  NSDateFormatter* formatter = [[NSDateFormatter alloc] init];
  formatter.locale     = [NSLocale localeWithLocaleIdentifier:FIXED_LOCALE];
  formatter.dateFormat = PROPOSAL_FORMAT;
  return [NSString stringWithFormat:@"%@-%@", demo.lastPathComponent.stringByDeletingPathExtension, [formatter stringFromDate:date]];
}

- (instancetype)initWithProposal:(NSString*)proposal listener:(id<SaveSnapshotAlertListener>)listener {
  self = [super init];
  if (self) {
    _listener   = listener;
    _controller = [UIAlertController alertControllerWithTitle:TITLE message:ASKED preferredStyle:UIAlertControllerStyleAlert];
    [_controller addTextFieldWithConfigurationHandler:^(UITextField* field) {
      field.text            = proposal;
      field.clearButtonMode = UITextFieldViewModeAlways;
    }];
    [self addActions];
  }
  return self;
}

- (void)addActions {
  __weak SaveSnapshotAlert* weakSelf = self;
  UIAlertAction*            save     = [UIAlertAction actionWithTitle:SAVE style:UIAlertActionStyleDefault handler:^(UIAlertAction* action) {
    [weakSelf choose];
  }];
  [_controller addAction:[UIAlertAction actionWithTitle:CANCEL style:UIAlertActionStyleCancel handler:^(UIAlertAction* action) {
    [weakSelf cancel];
  }]];
  [_controller addAction:save];
  _controller.preferredAction = save;
}

- (void)choose {
  [_listener saveSnapshotAlert:self didChoose:_controller.textFields.firstObject.text ?: @""];
}

- (void)cancel {
  [_listener saveSnapshotAlertDidCancel:self];
}

@end
