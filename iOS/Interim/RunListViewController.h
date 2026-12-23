#import <UIKit/UIKit.h>

#include <string>

class ResourceFiles;
class RoomCatalogue;
class RunCatalogue;

@class RunListViewController;

@protocol RunListDelegate <NSObject>

- (void)runList:(RunListViewController*)runList didChooseRunAt:(int)index;

- (void)runList:(RunListViewController*)runList didChooseRoomAt:(int)index;

- (void)runListDidAskForHelp:(RunListViewController*)runList;

- (void)runListDidAskForAbout:(RunListViewController*)runList;

@end

@interface RunListViewController : UITableViewController

- (instancetype)initWithCatalogue:(const RunCatalogue*)catalogue
                            rooms:(const RoomCatalogue*)rooms
                       restricted:(const std::string&)restricted
                            files:(const ResourceFiles*)files
                         delegate:(id<RunListDelegate>)delegate NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithStyle:(UITableViewStyle)style NS_UNAVAILABLE;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

@end
