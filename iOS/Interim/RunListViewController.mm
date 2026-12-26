#import "RunListViewController.h"

#import "CreditsViewController.h"
#import "DesktopDither.h"
#import "LobbyBandView.h"
#import "LobbyCaptionView.h"
#import "LobbyCardCell.h"
#import "LobbyPalette.h"
#import "LobbyThumbnails.h"
#import "LobbyToolsView.h"
#import "PageGeometry.hpp"

#include "ResourceFiles.hpp"
#include "Room.hpp"
#include "Run.hpp"
#include "RunCatalogue.hpp"
#include "lobby/LobbyCard.hpp"
#include "lobby/LobbyPage.hpp"
#include "room/LobbyEntry.hpp"
#include "room/LobbySelection.hpp"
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
static NSString* const ENCYCLOPEDIA   = @"Encyclopedia";
static NSString* const ALL_ENTRIES    = @"";
static NSString* const HELP           = @"Help";
static NSString* const OPEN           = @"Open a snapshot";
static NSString* const OPEN_ICON      = @"folder";
static NSString* const MORE           = @"More";
static NSString* const MORE_ICON      = @"ellipsis.circle";
static NSString* const NONE_FOUND     = @"No demo has that text.";
static NSString* const TITLE_ICON     = @"TitleIcon";
static NSString* const ABOUT_INTERIM  = @"About Interim";
static NSString* const OK             = @"OK";
static NSString* const LINE           = @"\n";
static NSString* const SPACE          = @"  ";
static const CGFloat   BAND_PADDING   = 12;
static const CGFloat   TITLE_SIZE     = 17;
static const CGFloat   STRIP_SIZE     = 20;
static const CGFloat   UNMEASURED     = 0;

enum LobbySection : NSInteger {
  TOOLS_SECTION,
  ROOMS_SECTION,
  RUNS_SECTION,
  SECTIONS
};

static NSString* textOf(const std::string& text) {
  return [NSString stringWithUTF8String:text.c_str()];
}

@implementation RunListViewController {
  const RunCatalogue*                           _catalogue;
  const RoomCatalogue*                          _rooms;
  std::unique_ptr<LobbySelection>               _selection;
  std::vector<int>                              _shownRooms;
  std::vector<int>                              _shownRuns;
  std::string                                   _folder;
  std::string                                   _restricted;
  const ResourceFiles*                          _files;
  __weak id<RunListDelegate>                    _delegate;
  LobbyToolsView*                               _tools;
  LobbyThumbnails*                              _thumbnails;
  LobbyCardCell*                                _measuredCard;
  NSMutableDictionary<NSIndexPath*, NSNumber*>* _rowBodyHeights;
  CGSize                                        _laidOutPage;
}

- (instancetype)initWithCatalogue:(const RunCatalogue*)catalogue
                            rooms:(const RoomCatalogue*)rooms
                           folder:(const std::string&)folder
                       restricted:(const std::string&)restricted
                            files:(const ResourceFiles*)files
                         delegate:(id<RunListDelegate>)delegate {
  self = [super initWithCollectionViewLayout:[[UICollectionViewFlowLayout alloc] init]];
  if (self) {
    _catalogue      = catalogue;
    _rooms          = rooms;
    _folder         = folder;
    _restricted     = restricted;
    _files          = files;
    _selection      = std::make_unique<LobbySelection>([self entries]);
    _delegate       = delegate;
    _thumbnails     = [[LobbyThumbnails alloc] init];
    _rowBodyHeights = [NSMutableDictionary dictionary];
    self.title      = TITLE;
  }
  return self;
}

- (std::vector<LobbyEntry>)entries {
  std::vector<LobbyEntry> entries;
  for (int index = 0; index < _rooms->size(); index++) {
    entries.push_back([self entryOf:_rooms->room(index)]);
  }
  for (int index = 0; index < _catalogue->size(); index++) {
    entries.push_back([self entryOf:_catalogue->room(index)]);
  }
  return entries;
}

- (LobbyEntry)entryOf:(const Room&)room {
  return LobbyEntry(room, room.snapshotsIn(_restricted, _files));
}

- (void)viewDidLoad {
  [super viewDidLoad];
  self.collectionView.backgroundColor      = [DesktopDither flatGray];
  self.collectionView.alwaysBounceVertical = YES;
  self.collectionView.keyboardDismissMode  = UIScrollViewKeyboardDismissModeOnDrag;
  [self.collectionView registerClass:LobbyCardCell.class forCellWithReuseIdentifier:CARD];
  [self.collectionView registerClass:LobbyBandView.class forSupplementaryViewOfKind:UICollectionElementKindSectionHeader withReuseIdentifier:BAND];
  [self.collectionView registerClass:LobbyBandView.class forSupplementaryViewOfKind:UICollectionElementKindSectionFooter withReuseIdentifier:BAND];
  [self dressTheBar];
  [self offerTheTools];
  [self selectTheCards];
  [self registerForTraitChanges:@[ UITraitPreferredContentSizeCategory.class ] withAction:@selector(showTheCardsAgain)];
}

- (void)dressTheBar {
  UINavigationBarAppearance* bar = [[UINavigationBarAppearance alloc] init];
  [bar configureWithOpaqueBackground];
  bar.backgroundColor                      = LobbyPalette.surface;
  self.navigationItem.standardAppearance   = bar;
  self.navigationItem.compactAppearance    = bar;
  self.navigationItem.scrollEdgeAppearance = bar;
  self.navigationItem.titleView            = [self titleLabel];
  self.navigationItem.leftBarButtonItem    = [self titleIcon];
}

- (void)offerTheTools {
  __weak RunListViewController* lobby = self;
  _tools = [[LobbyToolsView alloc] initWithFiltersView:[[LobbyFiltersView alloc] initWithFilters:_selection->filters() onChoice:^(const std::string& filter) {
    [lobby choose:filter];
  }]];
  [self.collectionView addSubview:_tools];
  [_tools.aboutButton addTarget:self action:@selector(askForAbout) forControlEvents:UIControlEventTouchUpInside];
  [_tools.searchField addTarget:self action:@selector(search) forControlEvents:UIControlEventEditingChanged];
  [_tools.searchField addTarget:self action:@selector(endTheSearch) forControlEvents:UIControlEventEditingDidEndOnExit];
}

- (void)choose:(const std::string&)filter {
  _selection->choose(filter);
  _tools.searchField.text = textOf(_selection->text());
  [self showTheSelection];
}

- (void)search {
  _selection->search(_tools.searchField.text.UTF8String);
  [self showTheSelection];
}

- (void)endTheSearch {
  [_tools.searchField resignFirstResponder];
}

- (void)showTheSelection {
  [self selectTheCards];
  [_rowBodyHeights removeAllObjects];
  [UIView performWithoutAnimation:^{
    [self.collectionView reloadSections:[NSIndexSet indexSetWithIndexesInRange:NSMakeRange(ROOMS_SECTION, SECTIONS - ROOMS_SECTION)]];
  }];
}

- (void)selectTheCards {
  _shownRooms = [self shownOf:_rooms->size() from:0];
  _shownRuns  = [self shownOf:_catalogue->size() from:_rooms->size()];
  [_tools.filtersView showChosen:_selection->filter()];
}

- (std::vector<int>)shownOf:(int)size from:(int)first {
  std::vector<int> shown;
  for (int index = 0; index < size; index++) {
    if (_selection->shows(first + index)) {
      shown.push_back(index);
    }
  }
  return shown;
}

- (NSArray<UIBarButtonItem*>*)barButtons {
  if ([self page].isCompact()) {
    return @[ [self moreButton] ];
  }
  return @[ [self barButton:CREDITS action:@selector(showCredits)], [self barButton:HELP action:@selector(askForHelp)], [self barButton:ENCYCLOPEDIA action:@selector(askForTheEncyclopedia)], [self openButton] ];
}

- (UIBarButtonItem*)moreButton {
  UIMenu* menu = [UIMenu menuWithChildren:@[
    [self menuAction:OPEN action:@selector(askToOpenASnapshot)],
    [self menuAction:ENCYCLOPEDIA action:@selector(askForTheEncyclopedia)],
    [self menuAction:HELP action:@selector(askForHelp)],
    [self menuAction:CREDITS action:@selector(showCredits)]
  ]];
  UIBarButtonItem* button   = [[UIBarButtonItem alloc] initWithImage:[UIImage systemImageNamed:MORE_ICON] menu:menu];
  button.accessibilityLabel = MORE;
  return [self dressed:button];
}

- (UIAction*)menuAction:(NSString*)title action:(SEL)action {
  __weak RunListViewController* lobby = self;
  return [UIAction actionWithTitle:title image:nil identifier:nil handler:^(UIAction* chosen) {
    [UIApplication.sharedApplication sendAction:action to:lobby from:nil forEvent:nil];
  }];
}

- (UIBarButtonItem*)openButton {
  UIBarButtonItem* button   = [[UIBarButtonItem alloc] initWithImage:[UIImage systemImageNamed:OPEN_ICON] style:UIBarButtonItemStylePlain target:self action:@selector(askToOpenASnapshot)];
  button.accessibilityLabel = OPEN;
  return [self dressed:button];
}

- (UIBarButtonItem*)barButton:(NSString*)title action:(SEL)action {
  return [self dressed:[[UIBarButtonItem alloc] initWithTitle:title style:UIBarButtonItemStylePlain target:self action:action]];
}

- (UIBarButtonItem*)dressed:(UIBarButtonItem*)button {
  button.tintColor = LobbyPalette.text;
  [self hideTheGlassUnder:button];
  return button;
}

- (UILabel*)titleLabel {
  UILabel* label            = [[UILabel alloc] init];
  label.text                = TITLE;
  label.font                = [UIFont systemFontOfSize:TITLE_SIZE weight:UIFontWeightSemibold];
  label.textColor           = LobbyPalette.text;
  label.accessibilityTraits = UIAccessibilityTraitHeader;
  return label;
}

- (void)hideTheGlassUnder:(UIBarButtonItem*)item {
  if (@available(iOS 26.0, *)) {
    item.hidesSharedBackground = YES;
  }
}

- (UIBarButtonItem*)titleIcon {
  UIImage*         icon   = [[UIImage imageNamed:TITLE_ICON] imageWithRenderingMode:UIImageRenderingModeAlwaysOriginal];
  UIBarButtonItem* item   = [[UIBarButtonItem alloc] initWithImage:icon style:UIBarButtonItemStylePlain target:self action:@selector(askForAboutInterim)];
  item.accessibilityLabel = ABOUT_INTERIM;
  [self hideTheGlassUnder:item];
  return item;
}

- (void)askForAboutInterim {
  [_delegate runListDidAskForAboutInterim:self];
}

- (void)askForAbout {
  [_delegate runListDidAskForAbout:self];
}

- (void)askToOpenASnapshot {
  [_delegate runListDidAskToOpenASnapshot:self];
}

- (void)askForTheEncyclopedia {
  [self askToRead:ALL_ENTRIES];
}

- (void)askToRead:(NSString*)entry {
  [_delegate runList:self didAskToRead:entry];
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

- (void)viewWillLayoutSubviews {
  [super viewWillLayoutSubviews];
  const CGSize page = [self pageSize];
  if (!CGSizeEqualToSize(page, _laidOutPage)) {
    _laidOutPage                            = page;
    self.navigationItem.rightBarButtonItems = [self barButtons];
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
  [self placeTheTools];
  _measuredCard = [[LobbyCardCell alloc] initWithFrame:CGRectZero];
  [_rowBodyHeights removeAllObjects];
  [self.collectionViewLayout invalidateLayout];
  [self.collectionView reloadData];
}

- (NSInteger)numberOfSectionsInCollectionView:(UICollectionView*)collectionView {
  return SECTIONS;
}

- (const std::vector<int>&)shownIn:(NSInteger)section {
  return section == ROOMS_SECTION ? _shownRooms : _shownRuns;
}

- (NSInteger)collectionView:(UICollectionView*)collectionView numberOfItemsInSection:(NSInteger)section {
  return section == TOOLS_SECTION ? 0 : (NSInteger) [self shownIn:section].size();
}

- (int)indexAt:(NSIndexPath*)indexPath {
  return [self shownIn:indexPath.section].at((size_t) indexPath.item);
}

- (LobbyCard)cardAt:(NSIndexPath*)indexPath {
  const int index = [self indexAt:indexPath];
  return indexPath.section == ROOMS_SECTION ? LobbyCard::ofRoom(_rooms->room(index), _folder, _restricted, _files) : LobbyCard::ofRun(_catalogue->room(index), _folder, _restricted, _files);
}

- (std::string)commandFoundAt:(NSIndexPath*)indexPath {
  const int first = indexPath.section == ROOMS_SECTION ? 0 : _rooms->size();
  return _selection->commandFoundIn(first + [self indexAt:indexPath]);
}

- (UICollectionViewCell*)collectionView:(UICollectionView*)collectionView cellForItemAtIndexPath:(NSIndexPath*)indexPath {
  LobbyCardCell*       cell  = [collectionView dequeueReusableCellWithReuseIdentifier:CARD forIndexPath:indexPath];
  const LobbyCard      card  = [self cardAt:indexPath];
  const LobbyCardShape shape = [self shapeAt:indexPath];
  [cell showCard:card command:[self commandFoundAt:indexPath] shape:shape];
  cell.onStory = [self readerOf:textOf(card.entry())];
  [cell showThumbnail:card.hasScreenshot() ? [_thumbnails thumbnailOf:textOf(card.screenshot()) shape:shape] : nil];
  return cell;
}

- (void (^)(void))readerOf:(NSString*)entry {
  __weak RunListViewController* lobby = self;
  return ^{
    [lobby askToRead:entry];
  };
}

- (CGSize)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout sizeForItemAtIndexPath:(NSIndexPath*)indexPath {
  const LobbyCardShape shape = [self shapeAt:indexPath];
  return CGSizeMake(shape.width(), shape.height());
}

- (LobbyCardShape)shapeAt:(NSIndexPath*)indexPath {
  return [self page].cardShape([self rowBodyHeightAt:indexPath]);
}

- (CGFloat)rowBodyHeightAt:(NSIndexPath*)indexPath {
  const NSInteger    columns = [self page].columns();
  NSIndexPath* const first   = [NSIndexPath indexPathForItem:indexPath.item - indexPath.item % columns inSection:indexPath.section];
  if (_rowBodyHeights[first] == nil) {
    _rowBodyHeights[first] = @([self tallestBodyOfTheRowFrom:first columns:columns]);
  }
  return _rowBodyHeights[first].doubleValue;
}

- (CGFloat)tallestBodyOfTheRowFrom:(NSIndexPath*)first columns:(NSInteger)columns {
  const NSInteger end     = std::min(first.item + columns, [self collectionView:self.collectionView numberOfItemsInSection:first.section]);
  CGFloat         tallest = 0;
  for (NSInteger item = first.item; item < end; item++) {
    NSIndexPath* const place = [NSIndexPath indexPathForItem:item inSection:first.section];
    [_measuredCard showCard:[self cardAt:place] command:[self commandFoundAt:place] shape:[self page].cardShape(UNMEASURED)];
    tallest = std::max(tallest, [_measuredCard bodyHeight]);
  }
  return tallest;
}

- (UIEdgeInsets)sideInsets {
  const UIEdgeInsets safe   = self.view.safeAreaInsets;
  const CGFloat      margin = [self page].sideMargin();
  return UIEdgeInsetsMake(0, safe.left + margin, 0, safe.right + margin);
}

- (UIEdgeInsets)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout insetForSectionAtIndex:(NSInteger)section {
  return section == TOOLS_SECTION ? [self spaceOfTheTools] : [self sideInsets];
}

- (UIEdgeInsets)spaceOfTheTools {
  return UIEdgeInsetsMake(CGRectGetMaxY(_tools.frame) + BAND_PADDING, 0, 0, 0);
}

- (CGFloat)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout minimumLineSpacingForSectionAtIndex:(NSInteger)section {
  return [self page].gap();
}

- (CGFloat)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout minimumInteritemSpacingForSectionAtIndex:(NSInteger)section {
  return [self page].gap();
}

- (void)placeTheTools {
  const UIEdgeInsets insets = [self bandInsets];
  const CGFloat      width  = self.collectionView.bounds.size.width - insets.left - insets.right;
  _tools.frame              = CGRectMake(insets.left, insets.top, width, [_tools heightForWidth:width compact:[self page].isCompact()]);
}

- (UIEdgeInsets)bandInsets {
  UIEdgeInsets insets = [self sideInsets];
  insets.top          = [self page].gap();
  insets.bottom       = BAND_PADDING;
  return insets;
}

- (UIEdgeInsets)insetsOverSection:(NSInteger)section {
  UIEdgeInsets insets = [self bandInsets];
  if ([self putsAStripOverSection:section]) {
    insets.left  = 0;
    insets.right = 0;
  }
  return insets;
}

- (CGSize)sizeOfBandWith:(NSArray<UIView*>*)parts insets:(UIEdgeInsets)insets {
  const CGFloat width = self.collectionView.bounds.size.width;
  return CGSizeMake(width, [LobbyBandView heightOfParts:parts insets:insets width:width]);
}

- (CGSize)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout referenceSizeForHeaderInSection:(NSInteger)section {
  return [self sizeOfBandWith:[self partsOverSection:section] insets:[self insetsOverSection:section]];
}

- (CGSize)collectionView:(UICollectionView*)collectionView layout:(UICollectionViewLayout*)layout referenceSizeForFooterInSection:(NSInteger)section {
  return [self sizeOfBandWith:[self partsUnderSection:section] insets:[self bandInsets]];
}

- (UICollectionReusableView*)collectionView:(UICollectionView*)collectionView viewForSupplementaryElementOfKind:(NSString*)kind atIndexPath:(NSIndexPath*)indexPath {
  const bool     isHeader = [kind isEqualToString:UICollectionElementKindSectionHeader];
  LobbyBandView* band     = [collectionView dequeueReusableSupplementaryViewOfKind:kind withReuseIdentifier:BAND forIndexPath:indexPath];
  if (isHeader) {
    [band showParts:[self partsOverSection:indexPath.section] insets:[self insetsOverSection:indexPath.section]];
  }
  else {
    [band showParts:[self partsUnderSection:indexPath.section] insets:[self bandInsets]];
  }
  return band;
}

- (NSArray<UIView*>*)partsOverSection:(NSInteger)section {
  if (section == TOOLS_SECTION) {
    return @[];
  }
  if (section == ROOMS_SECTION && [self findsNothing]) {
    return @[ [self captionOf:{ NONE_FOUND.UTF8String } color:LobbyPalette.text] ];
  }
  if (![self hasATitleOverSection:section]) {
    return @[];
  }
  return @[ section == ROOMS_SECTION ? [self titleOf:ROOMS help:ROOMS_HELP] : [self titleOf:RUNS help:RUNS_HELP] ];
}

- (bool)hasATitleOverSection:(NSInteger)section {
  return section != TOOLS_SECTION && _rooms->size() > 0 && ![self shownIn:section].empty();
}

- (bool)putsAStripOverSection:(NSInteger)section {
  return [self hasATitleOverSection:section] && ![self page].isCompact();
}

- (NSArray<UIView*>*)partsUnderSection:(NSInteger)section {
  if (section == TOOLS_SECTION) {
    return @[];
  }
  const std::vector<std::string>& problems = section == ROOMS_SECTION ? _rooms->problems() : _catalogue->problems();
  return problems.empty() ? @[] : @[ [self captionOf:problems color:LobbyPalette.danger] ];
}

- (bool)findsNothing {
  return !_selection->text().empty() && _shownRooms.empty() && _shownRuns.empty();
}

- (LobbyCaptionView*)titleOf:(NSString*)title help:(NSString*)help {
  if ([self page].isCompact()) {
    return [self caption:[LobbyCaptionView pill]
                  saying:title
                      in:[UIFont preferredFontForTextStyle:UIFontTextStyleHeadline]
                    help:help
                      in:[UIFont preferredFontForTextStyle:UIFontTextStyleFootnote]];
  }
  return [self caption:[self strip] saying:title in:[self stripFont] help:help in:[UIFont preferredFontForTextStyle:UIFontTextStyleSubheadline]];
}

- (LobbyCaptionView*)strip {
  const UIEdgeInsets sides = [self sideInsets];
  return [LobbyCaptionView stripOfWidth:self.collectionView.bounds.size.width left:sides.left right:sides.right];
}

- (UIFont*)stripFont {
  return [[UIFontMetrics metricsForTextStyle:UIFontTextStyleHeadline] scaledFontForFont:[UIFont systemFontOfSize:STRIP_SIZE weight:UIFontWeightSemibold]];
}

- (LobbyCaptionView*)caption:(LobbyCaptionView*)caption saying:(NSString*)title in:(UIFont*)titleFont help:(NSString*)help in:(UIFont*)helpFont {
  NSMutableAttributedString* text = [[NSMutableAttributedString alloc] initWithString:[title stringByAppendingString:SPACE]
                                                                           attributes:[self attributesOf:titleFont color:LobbyPalette.text]];
  [text appendAttributedString:[[NSAttributedString alloc] initWithString:help attributes:[self attributesOf:helpFont color:LobbyPalette.muted]]];
  caption.label.attributedText      = text;
  caption.label.accessibilityTraits = UIAccessibilityTraitHeader;
  return caption;
}

- (LobbyCaptionView*)captionOf:(const std::vector<std::string>&)texts color:(UIColor*)color {
  LobbyCaptionView*          caption = [LobbyCaptionView pill];
  NSMutableArray<NSString*>* lines   = [NSMutableArray array];
  for (const std::string& text : texts) {
    [lines addObject:textOf(text)];
  }
  caption.label.attributedText = [[NSAttributedString alloc] initWithString:[lines componentsJoinedByString:LINE] attributes:[self attributesOf:[UIFont preferredFontForTextStyle:UIFontTextStyleFootnote] color:color]];
  return caption;
}

- (NSDictionary<NSAttributedStringKey, id>*)attributesOf:(UIFont*)font color:(UIColor*)color {
  return @{ NSFontAttributeName : font, NSForegroundColorAttributeName : color };
}

- (void)collectionView:(UICollectionView*)collectionView didSelectItemAtIndexPath:(NSIndexPath*)indexPath {
  const LobbyCard card = [self cardAt:indexPath];
  [collectionView deselectItemAtIndexPath:indexPath animated:NO];
  if (!card.isAvailable()) {
    [self explain:card];
  }
  else if (indexPath.section == ROOMS_SECTION) {
    [_delegate runList:self didChooseRoomAt:[self indexAt:indexPath]];
  }
  else {
    [_delegate runList:self didChooseRunAt:[self indexAt:indexPath]];
  }
}

- (void)explain:(const LobbyCard&)card {
  UIAlertController* alert = [UIAlertController alertControllerWithTitle:textOf(card.name()) message:textOf(card.explanation()) preferredStyle:UIAlertControllerStyleAlert];
  [alert addAction:[UIAlertAction actionWithTitle:OK style:UIAlertActionStyleDefault handler:nil]];
  [self presentViewController:alert animated:YES completion:nil];
}

@end
