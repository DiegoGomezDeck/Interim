#import <UIKit/UIKit.h>

@class SaveSnapshotAlert;

@protocol SaveSnapshotAlertListener <NSObject>

- (void)saveSnapshotAlert:(SaveSnapshotAlert*)alert didChoose:(NSString*)label;

- (void)saveSnapshotAlertDidCancel:(SaveSnapshotAlert*)alert;

@end

@interface SaveSnapshotAlert : NSObject

@property(nonatomic, readonly) UIAlertController* controller;

+ (NSString*)proposalOf:(NSString*)demo at:(NSDate*)date;

- (instancetype)initWithProposal:(NSString*)proposal listener:(id<SaveSnapshotAlertListener>)listener NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;

- (void)choose;

- (void)cancel;

@end
