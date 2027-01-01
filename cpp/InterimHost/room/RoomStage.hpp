#ifndef RoomStage_hpp
#define RoomStage_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/AltoDrawing.hpp"
#include "room/AltoPage.hpp"
#include "room/AltoPortrait.hpp"
#include "room/DeviceLight.hpp"
#include "room/DeviceState.hpp"
#include "room/DoverPlace.hpp"
#include "room/DrawnBox.hpp"
#include "room/DrawnDevice.hpp"
#include "room/HelpPlace.hpp"
#include "room/MachineFocus.hpp"
#include "room/PinchTurn.hpp"
#include "room/PrintedSheets.hpp"
#include "room/RoomSchematic.hpp"
#include "room/RoomStop.hpp"
#include "room/RoomWiring.hpp"
#include "room/TridentPlace.hpp"
#include "room/ScreenPlacement.hpp"
#include "room/TypingPlace.hpp"
#include "screen/ScreenScaling.hpp"

#include <optional>
#include <vector>


class RoomStage {
private:
  static constexpr double CARD_INSET         = 4;
  static constexpr double LEAST_FOCUS_GROWTH = 1.2;
  static constexpr double LEAST_WIRED_SIZE   = 0.85;

  MachineFocus* const _focus;
  const int           _machines;
  AltoPage            _page;
  AltoPage            _window;
  RoomStop            _stop;
  RoomStop            _stopBeforeAlone;
  std::optional<int>  _focused;
  bool                _hasPanelButton;
  RoomWiring          _wiring;
  bool                _showsWiring;
  AltoPortrait        _portrait;
  std::vector<bool>   _power;

  bool isRoomOfOne() const;

  DeviceState stateOfTheDevicesOf(int machine) const;

  DeviceState stateOfTheFirstDriveOf(int machine) const;

  bool hasMachine(int machine) const;

  AltoPage pageAt(RoomStop stop) const;

  ScreenPlacement placementAt(RoomStop stop) const;

  ScreenPlacement placementWith(const RoomWiring& wiring, RoomStop stop) const;

  ScreenPlacement placementOf(const std::vector<AltoGroup>& groups, const RoomWiring& wiring, RoomStop stop) const;

  std::vector<AltoGroup> groupsWith(const RoomWiring& wiring, const PageSize& alto, bool hasDoversUnder, bool spreads) const;

  ScreenPlacement placementWithDovers(const RoomWiring& wiring, RoomStop stop, bool spreads) const;

  static bool hasDover(const RoomWiring& wiring, int machine);

  std::vector<AltoDevice> firstDrivesDrawnIn(AltoPortrait portrait, const RoomWiring& wiring, int machine) const;

  bool isOnTheFloor(const AltoDevice& device) const;

  std::vector<AltoDevice> devicesOnTheFloorOf(const RoomWiring& wiring, int machine) const;

  bool hasDevicesOnTheFloor(const RoomWiring& wiring) const;

  static bool hasDrawnDover(const RoomWiring& wiring);

  static void addWithShadows(const std::vector<DrawnBox>& pieces, const AltoFrames& alto, std::vector<DrawnBox>* boxes);

  DoverPlace doverPlaceOf(const AltoFrames& alto) const;

  AltoDrawing drawingAt(RoomStop stop) const;

  std::vector<PageRect> coversOfTheWaves() const;

  static void addLightOf(const AltoDevice& device, int machine, const PageRect& frame, const std::vector<PageRect>& covers, std::vector<DeviceLight>* lights);

  std::vector<DeviceLight> lightsOfTheDrawing() const;

  std::vector<DrawnDevice> drawnDevicesOf(const RoomWiring& wiring, const AltoFrames& frames, int machine) const;

  std::vector<HelpPlace> helpPlacesOfTheDevices() const;

  std::vector<HelpPlace> helpPlacesOfTheAltos() const;

  static bool showsTheHardware(RoomStop stop);

  bool showsTheWholeRoom(RoomStop stop) const;

  double zoomWith(const RoomWiring& wiring) const;

  bool hasSpaceFor(const RoomWiring& wiring) const;

  RoomWiring roomiestWiring() const;

  bool drawsAltosAt(RoomStop stop) const;

  bool isInTheCabinet(const AltoDevice& device) const;

  std::vector<AltoDevice> devicesDrawnWith(int machine, bool isInTheirCabinet) const;

  std::vector<AltoDevice> devicesInTheCabinetOf(int machine) const;

  std::vector<AltoDevice> devicesOnTheRackOf(int machine) const;

  RoomWiring wiringAt(RoomStop stop) const;

  RoomSchematic schematicOf(const RoomWiring& wiring, const ScreenPlacement& placement, RoomStop stop) const;

  bool reachesThePanelButton(const RoomWiring& wiring, const ScreenPlacement& placement, RoomStop stop) const;

  ScreenPlacement placementIn(const AltoPage& page, const std::vector<AltoGroup>& groups, const RowLanes& lanes, RoomStop stop) const;

  bool growsAtWholePixels(const AltoPage& page, const std::vector<AltoGroup>& groups, const RowLanes& lanes) const;

  const ScreenScaling& scalingAtWholePixels(const AltoPage& page, const std::vector<AltoGroup>& groups, const RowLanes& lanes) const;

  bool hasStop(int stop) const;

  bool step(int direction);

  void stopAt(RoomStop stop);

  bool moveFocus(int machine);

public:
  RoomStage(MachineFocus* focus, int machines, const PageSize& alto);

  RoomStage(const RoomStage&) = delete;

  RoomStage& operator=(const RoomStage&) = delete;

  void resize(const PageRect& page, const PageRect& window, double pixelsPerPoint);

  void showTitleBars(bool shown);

  void showPanelButton(bool shown);

  void wire(const RoomWiring& wiring);

  bool isWired() const;

  bool isWiringShown() const;

  void showWiring(bool shown);

  void showPower(int machine, bool isOn);

  void drawAltosAs(AltoPortrait portrait);

  void choosePortrait(AltoPortrait portrait);

  bool hasNamesOnTheMonitors() const;

  std::vector<DrawnBox> drawing() const;

  std::vector<DrawnDevice> drawnDevices() const;

  std::vector<DeviceLight> lights() const;

  std::vector<PrintedSheets> printedSheets() const;

  std::vector<TypingPlace> typingPlaces() const;

  std::vector<HelpPlace> helpPlaces() const;

  RoomSchematic schematic() const;

  PageRect panelButton() const;

  ScreenPlacement placement() const;

  PageRect cardOf(int machine, const PageSize& card) const;

  RoomStop stop() const;

  bool tap(const PagePoint& point);

  bool focus(int machine);

  bool spread(const PagePoint& point);

  bool pinch();

  bool turn(PinchTurn turn, const PagePoint& point);

  void toggleAlone(int machine);

  void showOverview();

  bool isTheLargest(int machine) const;

  bool canEnlarge() const;

  bool canReduce(int machine) const;

  void enlarge(int machine);

  void reduce();

  std::optional<int> focused() const;

};


#endif
