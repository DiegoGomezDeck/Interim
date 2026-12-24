#import "SaveSnapshotViewController.h"

static NSString* const  TITLE              = @"Save a snapshot";
static NSString* const  ASKED              = @"Everything here as it was when you tapped Save. You can start from it the next time you open this, or send it to someone.";
static NSString* const  DESCRIPTION        = @"Description";
static NSString* const  AUTHOR             = @"Author";
static NSString* const  ABOUT_NOTES        = @"What this snapshot is and who made it, if you want to say it. They show when someone chooses or opens it.";
static NSString* const  NOTHING            = @"";
static NSString* const  DISKS              = @"Disks";
static NSString* const  ABOUT_DISKS        = @"Whole, as they are now. Without them the snapshot has only what changed in each disk, and opens only where Interim has the same disks.";
static NSString* const  ROMS               = @"ROMs";
static NSString* const  ABOUT_ROMS         = @"Those of its Altos. Without them the snapshot opens only where Interim has them.";
static NSString* const  PROPOSAL_FORMAT    = @"yyyy-MM-dd HH.mm";
static NSString* const  FIXED_LOCALE       = @"en_US_POSIX";
static const CGFloat    DESCRIPTION_HEIGHT = 88;

@implementation SaveSnapshotViewController {
  __weak id<SaveSnapshotViewControllerDelegate> _delegate;
  NSArray<UITableViewCell*>*                    _cells;
  NSArray<NSString*>*                           _headers;
  NSArray<NSString*>*                           _footers;
}

+ (NSString*)proposalOf:(NSString*)demo at:(NSDate*)date {
  NSDateFormatter* formatter = [[NSDateFormatter alloc] init];
  formatter.locale     = [NSLocale localeWithLocaleIdentifier:FIXED_LOCALE];
  formatter.dateFormat = PROPOSAL_FORMAT;
  return [NSString stringWithFormat:@"%@-%@", demo.lastPathComponent.stringByDeletingPathExtension, [formatter stringFromDate:date]];
}

- (instancetype)initWithProposal:(NSString*)proposal delegate:(id<SaveSnapshotViewControllerDelegate>)delegate {
  self = [super initWithStyle:UITableViewStyleInsetGrouped];
  if (self) {
    _delegate                              = delegate;
    _nameField                             = [SaveSnapshotViewController fieldWith:proposal];
    _descriptionView                       = [SaveSnapshotViewController emptyTextView];
    _authorField                           = [SaveSnapshotViewController fieldWith:NOTHING];
    _authorField.accessibilityLabel        = AUTHOR;
    _disksSwitch                           = [SaveSnapshotViewController switchedOn];
    _romsSwitch                            = [SaveSnapshotViewController switchedOn];
    _cells                                 = @[ [self cellHolding:_nameField], [self cellHolding:_descriptionView], [self cellHolding:_authorField], [self cellOf:DISKS control:_disksSwitch], [self cellOf:ROMS control:_romsSwitch] ];
    _headers                               = @[ NOTHING, DESCRIPTION, AUTHOR, NOTHING, NOTHING ];
    _footers                               = @[ ASKED, NOTHING, ABOUT_NOTES, ABOUT_DISKS, ABOUT_ROMS ];
    self.title                             = TITLE;
    self.modalInPresentation               = YES;
    self.navigationItem.leftBarButtonItem  = [[UIBarButtonItem alloc] initWithBarButtonSystemItem:UIBarButtonSystemItemCancel target:self action:@selector(cancel)];
    self.navigationItem.rightBarButtonItem = [[UIBarButtonItem alloc] initWithBarButtonSystemItem:UIBarButtonSystemItemSave target:self action:@selector(choose)];
  }
  return self;
}

+ (UITextField*)fieldWith:(NSString*)proposal {
  UITextField* field    = [[UITextField alloc] init];
  field.text            = proposal;
  field.clearButtonMode = UITextFieldViewModeAlways;
  return field;
}

+ (UITextView*)emptyTextView {
  UITextView* view                       = [[UITextView alloc] init];
  view.font                              = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
  view.backgroundColor                   = UIColor.clearColor;
  view.textContainerInset                = UIEdgeInsetsZero;
  view.textContainer.lineFragmentPadding = 0;
  view.accessibilityLabel                = DESCRIPTION;
  [view.heightAnchor constraintEqualToConstant:DESCRIPTION_HEIGHT].active = YES;
  return view;
}

+ (UISwitch*)switchedOn {
  UISwitch* control = [[UISwitch alloc] init];
  control.on        = YES;
  return control;
}

- (UITableViewCell*)cellHolding:(UIView*)text {
  UITableViewCell* cell    = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
  UILayoutGuide*   margins = cell.contentView.layoutMarginsGuide;
  cell.selectionStyle      = UITableViewCellSelectionStyleNone;
  text.translatesAutoresizingMaskIntoConstraints = NO;
  [cell.contentView addSubview:text];
  [NSLayoutConstraint activateConstraints:@[
    [text.leadingAnchor constraintEqualToAnchor:margins.leadingAnchor],
    [text.trailingAnchor constraintEqualToAnchor:margins.trailingAnchor],
    [text.topAnchor constraintEqualToAnchor:margins.topAnchor],
    [text.bottomAnchor constraintEqualToAnchor:margins.bottomAnchor]
  ]];
  return cell;
}

- (UITableViewCell*)cellOf:(NSString*)text control:(UISwitch*)control {
  UITableViewCell*            cell    = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
  UIListContentConfiguration* content = [cell defaultContentConfiguration];
  content.text                        = text;
  cell.contentConfiguration           = content;
  cell.selectionStyle                 = UITableViewCellSelectionStyleNone;
  cell.accessoryView                  = control;
  control.accessibilityLabel          = text;
  return cell;
}

- (NSInteger)numberOfSectionsInTableView:(UITableView*)tableView {
  return (NSInteger) _cells.count;
}

- (NSInteger)tableView:(UITableView*)tableView numberOfRowsInSection:(NSInteger)section {
  return 1;
}

- (UITableViewCell*)tableView:(UITableView*)tableView cellForRowAtIndexPath:(NSIndexPath*)indexPath {
  return _cells[(NSUInteger) indexPath.section];
}

- (NSString*)tableView:(UITableView*)tableView titleForHeaderInSection:(NSInteger)section {
  return _headers[(NSUInteger) section].length > 0 ? _headers[(NSUInteger) section] : nil;
}

- (NSString*)tableView:(UITableView*)tableView titleForFooterInSection:(NSInteger)section {
  return _footers[(NSUInteger) section].length > 0 ? _footers[(NSUInteger) section] : nil;
}

- (void)choose {
  const SnapshotNotes notes((_descriptionView.text ?: NOTHING).UTF8String, (_authorField.text ?: NOTHING).UTF8String);
  [_delegate saveSnapshot:self didChoose:_nameField.text ?: NOTHING withNotes:notes withDisks:_disksSwitch.on withROMs:_romsSwitch.on];
}

- (void)cancel {
  [_delegate saveSnapshotDidCancel:self];
}

@end
