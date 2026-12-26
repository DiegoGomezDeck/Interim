#import "LobbyTraitsView.h"

#include "lobby/LobbyCardShape.hpp"

class LobbyCard;

@interface LobbyCardCell : UICollectionViewCell

@property(nonatomic, readonly) UIImageView*     thumbnailView;
@property(nonatomic, readonly) UILabel*         noScreenshotLabel;
@property(nonatomic, readonly) UIView*          panelView;
@property(nonatomic, readonly) UILabel*         nameLabel;
@property(nonatomic, readonly) UILabel*         descriptionLabel;
@property(nonatomic, readonly) UILabel*         commandLabel;
@property(nonatomic, readonly) UILabel*         noteLabel;
@property(nonatomic, readonly) LobbyTraitsView* traitsView;
@property(nonatomic, copy) void (^onStory)(void);

- (void)showCard:(const LobbyCard&)card command:(const std::string&)command shape:(const LobbyCardShape&)shape;

- (void)showThumbnail:(UIImage*)thumbnail;

- (CGFloat)bodyHeight;

@end
