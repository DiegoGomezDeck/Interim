#import "LobbyTableViewController.h"

#import <UIKit/UIKit.h>

#include "help/SnapshotNotes.hpp"

@class SaveSnapshotViewController;

@protocol SaveSnapshotViewControllerDelegate <NSObject>

- (void)saveSnapshot:(SaveSnapshotViewController*)controller didChoose:(NSString*)label withNotes:(const SnapshotNotes&)notes withDisks:(BOOL)disks withROMs:(BOOL)roms;

- (void)saveSnapshotDidCancel:(SaveSnapshotViewController*)controller;

@end

@interface SaveSnapshotViewController : LobbyTableViewController

@property(nonatomic, readonly) UITextField* nameField;
@property(nonatomic, readonly) UITextView*  descriptionView;
@property(nonatomic, readonly) UITextField* authorField;
@property(nonatomic, readonly) UISwitch*    disksSwitch;
@property(nonatomic, readonly) UISwitch*    romsSwitch;

+ (NSString*)proposalOf:(NSString*)demo at:(NSDate*)date;

- (instancetype)initWithProposal:(NSString*)proposal delegate:(id<SaveSnapshotViewControllerDelegate>)delegate NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithTitle:(NSString*)title NS_UNAVAILABLE;

- (void)choose;

- (void)cancel;

@end
