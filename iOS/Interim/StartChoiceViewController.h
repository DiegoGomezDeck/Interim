#import "LobbyTableViewController.h"

#import <UIKit/UIKit.h>

#include <string>

class InstalledPROMs;
class NamedSnapshot;
class ResourceFiles;
class Room;
class RoomSnapshot;
class UserSnapshots;

@class StartChoiceViewController;

@protocol StartChoiceDelegate <NSObject>

- (void)startChoiceDidChooseScratch:(StartChoiceViewController*)choice;

- (void)startChoice:(StartChoiceViewController*)choice didOpen:(const RoomSnapshot&)opened of:(const NamedSnapshot&)snapshot;

@end

@interface StartChoiceViewController : LobbyTableViewController

- (instancetype)initWithRoom:(const Room&)room
                  restricted:(const std::string&)restricted
                       proms:(const InstalledPROMs&)proms
                        user:(const UserSnapshots&)user
                       files:(const ResourceFiles*)files
                    delegate:(id<StartChoiceDelegate>)delegate NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithTitle:(NSString*)title NS_UNAVAILABLE;

- (void)deleteSnapshotAt:(int)index;

- (NSURL*)fileOfSnapshotAt:(int)index;

@end
