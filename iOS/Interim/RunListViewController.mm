#import "RunListViewController.h"

#import "CreditsViewController.h"
#import "DesktopDither.h"
#import "LobbyBandView.h"
#import "LobbyCaptionView.h"
#import "LobbyCardCell.h"
#import "LobbyPalette.h"
#import "LobbyThumbnails.h"
#import "PageGeometry.hpp"

#include "ResourceFiles.hpp"
#include "Room.hpp"
#include "Run.hpp"
#include "RunCatalogue.hpp"
#include "RunSelection.hpp"
#include "lobby/LobbyCard.hpp"
#include "lobby/LobbyPage.hpp"
#include "room/RoomCatalogue.hpp"

#include <algorithm>
#include <memory>
#include <vector>

static NSString* const CARD           = @"Card";
static NSString* const BAND           = @"Band";
static NSString* const TITLE          = @"Interim Alto Lobby";
static NSString* const ROOMS          = @"Rooms";
static NSString* const RUNS           = @"Runs";
static NSString* const ROOMS_HELP     = @"Spaces with several Altos connected over Ethernet";
static NSString* const RUNS_HELP      = @"One Alto";
static NSString* const CREDITS        = @"Credits";
static NSString* const HELP           = @"Help";
static NSString* const ABOUT          = @"A museum you can use";
static NSString* const ABOUT_HELP     = @"What the Xerox Alto was, who made it and what grew up on it";
static NSString* const ABOUT_ICON     = @"chevron.forward";
static NSString* const TITLE_ICON     = @"TitleIcon";
static NSString* const OK             = @"OK";
static NSString* const LINE           = @"\n";
static NSString* const SPACE          = @"  ";
static const CGFloat   ABOUT_PADDING  = 12;
static const CGFloat   WIDEST_ABOUT   = 820;
static const CGFloat   BORDER_WIDTH   = 1;
static const CGFloat   BAND_PADDING   = 12;

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation RunListViewController {
  const RunCatalogue*                           _catalogue;
  const RoomCatalogue*                          _rooms;
  std::unique_ptr<RunSelection>                 _selection;
  std::string                                   _restricted;
  const ResourceFiles*                          _files;
  __weak id<RunListDelegate>                    _delegate;
  LobbyThumbnails*                              _thumbnails;
  LobbyCardCell*                                _measuredCard;
  NSMutableDictionary<NSIndexPath*, NSNumber*>* _rowHeights;
  CGSize                                        _laidOutPage;
}

- (instancetype)initWithCatalogue:(const RunCatalogue*)catalogue
                            rooms:(const RoomCatalogue*)rooms
                       restricted:(const std::string&)restricted
                            files:(const ResourceFiles*)files
                         delegate:(id<RunListDelegate>)delegate {
  self = [super initWithCollectionViewLayout:[[UICollectionViewFlowLayout alloc] init]];
  if (self) {
    _catalogue  = catalogue;
    _rooms      = rooms;
    _selection  = std::make_unique<RunSelection>(catalogue);
    _restricted = restricted;
    _files      = files;
    _delegate   = delegate;
    _thumbnails = [[LobbyThumbnails alloc] init];
    _rowHeights = [NSMutableDictionary dictionary];
    self.title  = TITLE;
  }
  return self;
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.collectionView.alwaysBounceVertical = YES;
  [self.collectionView registerClass:LobbyCardCell.class forCellWithReuseIdentifier:CARD];
  [self.collectionView registerClass:LobbyBandView.class forSupplementaryViewOfKind:UICollectionElementKindSectionHeader withReuseIdentifier:BAND];
  [self.collectionView registerClass:LobbyBandView.class forSupplementaryViewOfKind:UICollectionElementKindSectionFooter withReuseIdentifier:BAND];
  [self dressTheBar];
  [self registerForTraitChanges:@[ UITraitPreferredContentSizeCategory.class ] withAction:@selector(showTheCardsAgain)];
}

- (void)dressTheBar {
  UINavigationBarAppearance* bar = [[UINavigationBarAppearance alloc] init];
  [bar configureWithOpaqueBackground];
  bar.backgroundColor                      = LobbyPalette.surface;
  bar.titleTextAttributes                  = @{ NSForegroundColorAttributeName : LobbyPalette.text };
  self.navigationItem.standardAppearance   = bar;
  self.navigationItem.compactAppearance    = bar;
  self.navigationItem.scrollEdgeAppearance = bar;
  self.navigationItem.leftBarButtonItem    = [self titleIcon];
  self.navigationItem.rightBarButtonItems  = @[ [self barButton:CREDITS action:@selector(showCredits)], [self barButton:HELP action:@selector(askForHelp)] ];
}

- (UIBarButtonItem*)barButton:(NSString*)title action:(SEL)action {
  UIBarButtonItem* button = [[UIBarButtonItem alloc] initWithTitle:title style:UIBarButtonItemStylePlain target:self action:action];
  button.tintColor        = LobbyPalette.text;
  return button;
}

- (UIBarButtonItem*)titleIcon {
  UIImageView*     icon = [[UIImageView alloc] initWithImage:[UIImage imageNamed:TITLE_ICON]];
  UIBarButtonItem* item = [[UIBarButtonItem alloc] initWithCustomView:icon];
  if (@available(iOS 26.0, *)) {
    item.hidesSharedBackground = YES;
  }
  return item;
}

- (void)askForAbout {
  [_delegate runListDidAskForAbout:self];
}

- (void)askForHelp {
  [_delegate runListDidAskForHelp:self];
}

- (void)showCredits {
  CreditsViewController* credits = [[CreditsViewController alloc] initWithLinkOpener:^(NSURL* link) {
    [UIApplication.sharedApplication openURL:link options:@{} completionHandler:nil];
  }];
  [self.navigationController pushViewController:credits animated:YES];
}

- (void)viewIsAppearing:(BOOL)animated {
  [super viewIsAppearing:animated];
  self.collectionView.backgroundColor = [DesktopDither colorAtScale:self.traitCollection.displayScale];
}

- (void)viewWillLayoutSubviews {
  [super viewWillLayoutSubviews];
  const CGSize page = [self pageSize];
  if (!CGSizeEqualToSize(page, _laidOutPage)) {
    _laidOutPage = page;
    [self showTheCardsAgain];
  }
}

- (CGSize)pageSize {
  const UIEdgeInsets safe = self.view.safeAreaInsets;
  const CGSize       size = self.view.bounds.size;
  return CGSizeMake(size.width - safe.left - safe.right, size.height);
}

- (LobbyPage)page {
  return LobbyPage(PageGeometry::sizeOf([self pageSize]));
}

- (void)showTheCardsAgain {
  _measuredCard = [[LobbyCardCell alloc] initWithFrame:CGRectZero];
  [_rowHeights removeAllObjects];
  [self.collectionViewLayout invalidateLayout];
  [self.collectionView reloadData];
}

- (bool)hasRooms {
  return _rooms->size() > 0;
}

- (bool)isRoomSection:(NSInteger)section {
  return [self hasRooms] && section == 0;
}

- (NSInteger)numberOfSectionsInCollectionView:(UICollectionView*)collectionView {
  return [self hasRooms] ? 2 : 1;
}

- (NSInteger)collectionView:(UICollectionView*)collectionView numberOfItemsInSection:(NSInteger)section {
  return [self isRoomSection:section] ? _rooms->size() : _selection->size();
}

- (LobbyCard)cardAt:(NSIndexPath*)indexPath {
  const int index = (int) indexPath.item;
  return [self isRoomSection:indexPath.section] ? LobbyCard::ofRoom(_rooms->room(index), _restricted, _files) : LobbyCard::ofRun(_selection->run(index), _restricted, _files);
}

- (UICollectionViewCell*)collectionView:(UICollectionView*)collectionView cellForItemAtIndexPath:(NSIndexPath*)indexPath {
  LobbyCardCell*       cell  = [collectionView dequeueReusableCellWithReuseIdentifier:CARD forIndexPath:indexPath];
  const LobbyCard      card  = [self cardAt:indexPath];
  const LobbyCardShape shape = [self page].cardShape();
  [cell showCard:card shape:shape];
  [cell showThumbnail:card.hasScreenshot() ? [_thumbnails thumbnailOf:textOf(card.screenshot()) size:PageGeometry::cgRectOf(shape.thumbnailFrame()).size] : nil];
  return cell;
}

- (CGSize)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout sizeForItemAtIndexPath:(NSIndexPath*)indexPath {
  return CGSizeMake([self page].cardWidth(), [self rowHeightAt:indexPath]);
}

- (CGFloat)rowHeightAt:(NSIndexPath*)indexPath {
  const NSInteger    columns = [self page].columns();
  NSIndexPath* const first   = [NSIndexPath indexPathForItem:indexPath.item - indexPath.item % columns inSection:indexPath.section];
  if (_rowHeights[first] == nil) {
    _rowHeights[first] = @([self tallestOfTheRowFrom:first columns:columns]);
  }
  return _rowHeights[first].doubleValue;
}

- (CGFloat)tallestOfTheRowFrom:(NSIndexPath*)first columns:(NSInteger)columns {
  const NSInteger end     = std::min(first.item + columns, [self collectionView:self.collectionView numberOfItemsInSection:first.section]);
  CGFloat         tallest = 0;
  for (NSInteger item = first.item; item < end; item++) {
    [_measuredCard showCard:[self cardAt:[NSIndexPath indexPathForItem:item inSection:first.section]] shape:[self page].cardShape()];
    tallest = std::max(tallest, [_measuredCard neededHeight]);
  }
  return tallest;
}

- (UIEdgeInsets)sideInsets {
  const UIEdgeInsets safe   = self.view.safeAreaInsets;
  const CGFloat      margin = [self page].sideMargin();
  return UIEdgeInsetsMake(0, safe.left + margin, 0, safe.right + margin);
}

- (UIEdgeInsets)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout insetForSectionAtIndex:(NSInteger)section {
  return [self sideInsets];
}

- (CGFloat)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout minimumLineSpacingForSectionAtIndex:(NSInteger)section {
  return [self page].gap();
}

- (CGFloat)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout minimumInteritemSpacingForSectionAtIndex:(NSInteger)section {
  return [self page].gap();
}

- (UIEdgeInsets)bandInsets {
  UIEdgeInsets insets = [self sideInsets];
  insets.top          = [self page].gap();
  insets.bottom       = BAND_PADDING;
  return insets;
}

- (CGSize)sizeOfBandWith:(NSArray<UIView*>*)parts {
  const CGFloat width = self.collectionView.bounds.size.width;
  return CGSizeMake(width, [LobbyBandView heightOfParts:parts insets:[self bandInsets] width:width]);
}

- (CGSize)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout referenceSizeForHeaderInSection:(NSInteger)section {
  return [self sizeOfBandWith:[self partsOverSection:section]];
}

- (CGSize)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout referenceSizeForFooterInSection:(NSInteger)section {
  return [self sizeOfBandWith:[self partsUnderSection:section]];
}

- (UICollectionReusableView*)collectionView:(UICollectionView*)collectionView viewForSupplementaryElementOfKind:(NSString*)kind atIndexPath:(NSIndexPath*)indexPath {
  const bool     isHeader = [kind isEqualToString:UICollectionElementKindSectionHeader];
  LobbyBandView* band     = [collectionView dequeueReusableSupplementaryViewOfKind:kind withReuseIdentifier:BAND forIndexPath:indexPath];
  [band showParts:isHeader ? [self partsOverSection:indexPath.section] : [self partsUnderSection:indexPath.section] insets:[self bandInsets]];
  return band;
}

- (NSArray<UIView*>*)partsOverSection:(NSInteger)section {
  NSMutableArray<UIView*>* parts = [NSMutableArray array];
  if (section == 0) {
    [parts addObject:[self aboutButton]];
  }
  if ([self hasRooms]) {
    [parts addObject:[self isRoomSection:section] ? [self titleOf:ROOMS help:ROOMS_HELP] : [self titleOf:RUNS help:RUNS_HELP]];
  }
  return parts;
}

- (NSArray<UIView*>*)partsUnderSection:(NSInteger)section {
  const std::vector<std::string>& problems = [self isRoomSection:section] ? _rooms->problems() : _catalogue->problems();
  NSMutableArray<UIView*>*        parts    = [NSMutableArray array];
  if (![self isRoomSection:section] && _selection->canToggle()) {
    [parts addObject:[self toggleButton]];
  }
  if (!problems.empty()) {
    [parts addObject:[self captionOf:problems]];
  }
  return parts;
}

- (UIButton*)aboutButton {
  UIButtonConfiguration* configuration = [self buttonConfigurationWith:ABOUT color:LobbyPalette.surface];
  configuration.subtitle       = ABOUT_HELP;
  configuration.titleAlignment = UIButtonConfigurationTitleAlignmentLeading;
  configuration.image          = [UIImage systemImageNamed:ABOUT_ICON];
  configuration.imagePlacement = NSDirectionalRectEdgeTrailing;
  configuration.imagePadding   = ABOUT_PADDING;
  UIButton*           button = [self buttonWith:configuration action:@selector(askForAbout)];
  NSLayoutConstraint* wide   = [button.widthAnchor constraintEqualToConstant:WIDEST_ABOUT];
  wide.priority              = UILayoutPriorityDefaultHigh;
  [NSLayoutConstraint activateConstraints:@[ wide, [button.widthAnchor constraintLessThanOrEqualToConstant:WIDEST_ABOUT] ]];
  return button;
}

- (UIButton*)toggleButton {
  return [self buttonWith:[self buttonConfigurationWith:textOf(_selection->toggleTitle()) color:LobbyPalette.highSurface] action:@selector(toggleTheRuns)];
}

- (UIButtonConfiguration*)buttonConfigurationWith:(NSString*)title color:(UIColor*)color {
  UIButtonConfiguration* configuration = [UIButtonConfiguration plainButtonConfiguration];
  configuration.title                      = title;
  configuration.baseForegroundColor        = LobbyPalette.text;
  configuration.background.backgroundColor = color;
  configuration.background.strokeColor     = LobbyPalette.border;
  configuration.background.strokeWidth     = BORDER_WIDTH;
  return configuration;
}

- (UIButton*)buttonWith:(UIButtonConfiguration*)configuration action:(SEL)action {
  UIButton* button = [UIButton buttonWithConfiguration:configuration primaryAction:nil];
  [button addTarget:self action:action forControlEvents:UIControlEventTouchUpInside];
  return button;
}

- (LobbyCaptionView*)titleOf:(NSString*)title help:(NSString*)help {
  LobbyCaptionView*          caption = [[LobbyCaptionView alloc] init];
  NSMutableAttributedString* text    = [[NSMutableAttributedString alloc] initWithString:[title stringByAppendingString:SPACE]
                                                                              attributes:[self attributesOf:UIFontTextStyleHeadline color:LobbyPalette.text]];
  [text appendAttributedString:[[NSAttributedString alloc] initWithString:help attributes:[self attributesOf:UIFontTextStyleFootnote color:LobbyPalette.muted]]];
  caption.label.attributedText      = text;
  caption.label.accessibilityTraits = UIAccessibilityTraitHeader;
  return caption;
}

- (LobbyCaptionView*)captionOf:(const std::vector<std::string>&)problems {
  LobbyCaptionView*          caption = [[LobbyCaptionView alloc] init];
  NSMutableArray<NSString*>* lines   = [NSMutableArray array];
  for (const std::string& problem : problems) {
    [lines addObject:textOf(problem)];
  }
  caption.label.attributedText = [[NSAttributedString alloc] initWithString:[lines componentsJoinedByString:LINE] attributes:[self attributesOf:UIFontTextStyleFootnote color:LobbyPalette.danger]];
  return caption;
}

- (NSDictionary<NSAttributedStringKey, id>*)attributesOf:(UIFontTextStyle)style color:(UIColor*)color {
  return @{ NSFontAttributeName : [UIFont preferredFontForTextStyle:style], NSForegroundColorAttributeName : color };
}

- (void)toggleTheRuns {
  _selection->toggle();
  [self showTheCardsAgain];
}

- (void)collectionView:(UICollectionView*)collectionView didSelectItemAtIndexPath:(NSIndexPath*)indexPath {
  const LobbyCard card = [self cardAt:indexPath];
  [collectionView deselectItemAtIndexPath:indexPath animated:NO];
  if (!card.isAvailable()) {
    [self explain:card];
  }
  else if ([self isRoomSection:indexPath.section]) {
    [_delegate runList:self didChooseRoomAt:(int) indexPath.item];
  }
  else {
    [_delegate runList:self didChooseRunAt:_selection->catalogueIndex((int) indexPath.item)];
  }
}

- (void)explain:(const LobbyCard&)card {
  UIAlertController* alert = [UIAlertController alertControllerWithTitle:textOf(card.name()) message:textOf(card.explanation()) preferredStyle:UIAlertControllerStyleAlert];
  [alert addAction:[UIAlertAction actionWithTitle:OK style:UIAlertActionStyleDefault handler:nil]];
  [self presentViewController:alert animated:YES completion:nil];
}

@end
