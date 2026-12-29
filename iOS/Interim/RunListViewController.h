#import <UIKit/UIKit.h>

#include <string>

class ResourceFiles;
class RoomCatalogue;
class RunCatalogue;

@class RunListViewController;

@protocol RunListDelegate <NSObject>

- (void)runList:(RunListViewController*)runList didChooseRunAt:(int)index;

- (void)runList:(RunListViewController*)runList didChooseRoomAt:(int)index;

- (void)runList:(RunListViewController*)runList didAskToRead:(NSString*)entry;

- (void)runListDidAskForHelp:(RunListViewController*)runList;

- (void)runListDidAskForAboutInterim:(RunListViewController*)runList;

- (void)runListDidAskForAbout:(RunListViewController*)runList;

- (void)runListDidAskToOpenASnapshot:(RunListViewController*)runList;

- (void)runListDidAppear:(RunListViewController*)runList;

@end

@interface RunListViewController : UICollectionViewController <UICollectionViewDelegateFlowLayout>

- (instancetype)initWithCatalogue:(const RunCatalogue*)catalogue
                            rooms:(const RoomCatalogue*)rooms
                           folder:(const std::string&)folder
                       restricted:(const std::string&)restricted
                            files:(const ResourceFiles*)files
                         delegate:(id<RunListDelegate>)delegate NS_DESIGNATED_INITIALIZER;

- (instancetype)initWithCollectionViewLayout:(UICollectionViewLayout*)layout NS_UNAVAILABLE;

- (instancetype)initWithNibName:(NSString*)nibName bundle:(NSBundle*)bundle NS_UNAVAILABLE;

- (instancetype)initWithCoder:(NSCoder*)coder NS_UNAVAILABLE;

- (void)showCredits;

@end
