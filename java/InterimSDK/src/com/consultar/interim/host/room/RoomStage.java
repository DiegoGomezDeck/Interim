package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import com.consultar.interim.host.screen.ScreenScaling;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class RoomStage {

   private static final double CARD_INSET         = 4;
   private static final double LEAST_FOCUS_GROWTH = 1.2;
   private static final double LEAST_WIRED_SIZE   = 0.85;

   private final MachineFocus _focus;
   private final int          _machines;
   private AltoPage           _page;
   private AltoPage           _window;
   private RoomStop           _stop;
   private RoomStop           _stopBeforeAlone;
   private Integer            _focused;
   private boolean            _hasPanelButton;
   private RoomWiring         _wiring;
   private boolean            _showsWiring;
   private AltoPortrait       _portrait;
   private ArrayList<Boolean> _power;

   private boolean isRoomOfOne() {
      return _machines == 1;
   }

   private DeviceState stateOfTheDevicesOf(int machine) {
      return _power.get(SharedConversions.toIndex(machine)) ? DeviceState.READY : DeviceState.OFF;
   }

   private DeviceState stateOfTheFirstDriveOf(int machine) {
      final DeviceState state = stateOfTheDevicesOf(machine);
      return state == DeviceState.READY && !_wiring.hasFirstPack(machine) ? DeviceState.EMPTY : state;
   }

   private boolean hasMachine(int machine) {
      return machine >= 0 && machine < _machines;
   }

   private AltoPage pageAt(RoomStop stop) {
      if (drawsAltosAt(stop)) {
         return _page.withTitleBars(TitleBars.onTheMonitors());
      }
      return stop == RoomStop.ALONE ? _window : _page;
   }

   private ScreenPlacement placementAt(RoomStop stop) {
      return placementWith(wiringAt(stop), stop);
   }

   private ScreenPlacement placementWith(final RoomWiring wiring, RoomStop stop) {
      final ScreenPlacement kept = placementWithDovers(wiring, stop, false);
      if (!hasDevicesOnTheFloor(wiring) && !RoomStage.hasDrawnDover(wiring)) {
         return kept;
      }
      final ScreenPlacement spread = placementWithDovers(wiring, stop, true);
      return kept.isLargerThan(spread) ? kept : spread;
   }

   private ScreenPlacement placementOf(final List<AltoGroup> groups, final RoomWiring wiring, RoomStop stop) {
      final RowLanes        lanes   = wiring.lanes();
      final AltoDrawing     drawing = drawingAt(stop);
      final AltoPage        page    = pageAt(stop).withAlto(drawing.size());
      final PanelButton     button  = new PanelButton(page.rect());
      final ScreenPlacement whole   = drawing.drawnIn(pageAt(stop), placementIn(page, groups, lanes, stop));
      if (!_hasPanelButton || !reachesThePanelButton(wiring, whole, stop)) {
         return whole;
      }
      final ScreenPlacement above  = drawing.drawnIn(pageAt(stop), placementIn(page.withRect(button.pageAbove()), groups, lanes, stop));
      final ScreenPlacement beside = drawing.drawnIn(pageAt(stop), placementIn(page.withRect(button.pageBeside()), groups, lanes, stop));
      return beside.isLargerThan(above) ? beside : above;
   }

   private List<AltoGroup> groupsWith(final RoomWiring wiring, final PageSize alto, boolean hasDoversUnder, boolean spreads) {
      ArrayList<AltoGroup> groups = new ArrayList<>();
      for (int machine = 0; machine < _machines; machine++) {
         final boolean  hasTrident  = !devicesOnTheFloorOf(wiring, machine).isEmpty();
         final PageSize withDevices = hasTrident ? TridentPlace.sizeWithPartOf(alto) : alto;
         if (!RoomStage.hasDover(wiring, machine)) {
            groups.add(hasTrident ? TridentPlace.beside(alto) : AltoGroup.of(alto));
         }
         else if (hasDoversUnder) {
            groups.add(DoverPlace.under(alto, withDevices));
         }
         else {
            groups.add(DoverPlace.behind(alto, withDevices, _portrait));
         }
      }
      return spreads ? new ArrayList<>(groups) : AltoGroup.withoutSpreading(groups);
   }

   private ScreenPlacement placementWithDovers(final RoomWiring wiring, RoomStop stop, boolean spreads) {
      final PageSize        alto   = drawingAt(stop).size();
      final ScreenPlacement behind = placementOf(groupsWith(wiring, alto, false, spreads), wiring, stop);
      if (!RoomStage.hasDrawnDover(wiring)) {
         return behind;
      }
      final ScreenPlacement under = placementOf(groupsWith(wiring, alto, true, spreads), wiring, stop);
      return behind.isLargerThan(under) ? behind : under;
   }

   private static boolean hasDover(final RoomWiring wiring, int machine) {
      return wiring.hasDrawnDevices() && wiring.hasDover(machine);
   }

   private List<AltoDevice> firstDrivesDrawnIn(AltoPortrait portrait, final RoomWiring wiring, int machine) {
      ArrayList<AltoDevice> devices = new ArrayList<>();
      if (_portrait != portrait || !wiring.hasDrawnDevices()) {
         return devices;
      }
      for (final AltoDevice device : wiring.devicesOf(machine)) {
         if (device.isOfEveryAlto()) {
            devices.add(device);
         }
      }
      return devices;
   }

   private boolean isOnTheFloor(final AltoDevice device) {
      return _portrait == AltoPortrait.WHOLE && device.kind() == DeviceKind.TRIDENT_T300;
   }

   private List<AltoDevice> devicesOnTheFloorOf(final RoomWiring wiring, int machine) {
      ArrayList<AltoDevice> devices = new ArrayList<>();
      if (!wiring.hasDrawnDevices()) {
         return devices;
      }
      for (final AltoDevice device : wiring.devicesOf(machine)) {
         if (isOnTheFloor(device)) {
            devices.add(device);
         }
      }
      return devices;
   }

   private boolean hasDevicesOnTheFloor(final RoomWiring wiring) {
      for (int machine = 0; machine < wiring.machines(); machine++) {
         if (!devicesOnTheFloorOf(wiring, machine).isEmpty()) {
            return true;
         }
      }
      return false;
   }

   private static boolean hasDrawnDover(final RoomWiring wiring) {
      for (int machine = 0; machine < wiring.machines(); machine++) {
         if (RoomStage.hasDover(wiring, machine)) {
            return true;
         }
      }
      return false;
   }

   private static void addWithShadows(final List<DrawnBox> pieces, final AltoFrames alto, List<DrawnBox> boxes) {
      final List<DrawnBox> shadows = DrawnShadows.of(pieces, AltoDrawing.unitOf(alto));
      boxes.addAll(shadows);
      boxes.addAll(pieces);
   }

   private DoverPlace doverPlaceOf(final AltoFrames alto) {
      return new DoverPlace(alto, _portrait);
   }

   private AltoDrawing drawingAt(RoomStop stop) {
      return AltoDrawing.of(RoomStage.showsTheHardware(stop) ? _portrait : AltoPortrait.SCREEN, _page.alto(), false);
   }

   private List<PageRect> coversOfTheWaves() {
      ArrayList<PageRect>   covers = new ArrayList<>();
      final ScreenPlacement placed = placement();
      for (int machine : placed.machines()) {
         covers.add(placed.framesOf(machine).monitor());
      }
      for (final DrawnDevice device : drawnDevices()) {
         if (device.device().fitsOnARack()) {
            covers.add(device.frame());
         }
         covers.add(device.name());
      }
      return covers;
   }

   private static void addLightOf(final AltoDevice device, int machine, final PageRect frame, final List<PageRect> covers, List<DeviceLight> lights) {
      final int           light   = AltoLights.indexOf(device);
      final DeviceDrawing drawing = DeviceDrawing.of(device.kind());
      if (AltoLights.isSound(light)) {
         lights.add(new DeviceLight(machine, light, drawing.lampIn(frame), new SoundWaves(frame, drawing.soundSourceIn(frame), covers)));
      }
      else if (light != AltoLights.NONE) {
         lights.add(new DeviceLight(machine, light, drawing.lampIn(frame)));
      }
   }

   private List<DeviceLight> lightsOfTheDrawing() {
      ArrayList<DeviceLight> lights  = new ArrayList<>();
      final RoomWiring       wiring  = wiringAt(_stop);
      final boolean          isWired = wiring.hasDrawnDevices();
      final List<PageRect>   covers  = coversOfTheWaves();
      final ScreenPlacement  placed  = placement();
      for (int machine : placed.machines()) {
         final AltoFrames       frames  = placed.framesOf(machine);
         final List<AltoDevice> cabinet = isWired ? devicesInTheCabinetOf(machine) : new ArrayList<>();
         if (_portrait == AltoPortrait.WHOLE) {
            lights.add(new DeviceLight(machine, AltoLights.FIRST_DIABLO,
                  DeviceDrawing.of(DeviceKind.SECOND_DIABLO).lampIn(AltoDrawing.firstDriveIn(frames.base(), !cabinet.isEmpty()))));
         }
         for (final AltoDevice device : firstDrivesDrawnIn(AltoPortrait.WITH_KEYBOARD, wiring, machine)) {
            lights.add(new DeviceLight(machine, AltoLights.indexOf(device), new DriveUnderTheDesk(frames, device).lamp()));
         }
         for (final AltoDevice device : cabinet) {
            RoomStage.addLightOf(device, machine, AltoDrawing.secondDriveIn(frames.base()), covers, lights);
         }
         for (final AltoDevice device : devicesOnTheFloorOf(wiring, machine)) {
            RoomStage.addLightOf(device, machine, new TridentPlace(frames).frame(), covers, lights);
         }
         if (RoomStage.hasDover(wiring, machine)) {
            RoomStage.addLightOf(GlobalMembersRoomStage.DOVER, machine, doverPlaceOf(frames).frame(), covers, lights);
         }
         for (final DrawnDevice device : new DeviceRack(frames.monitor(), isWired ? devicesOnTheRackOf(machine) : new ArrayList<>(), _page.rect())
               .devices()) {
            RoomStage.addLightOf(device.device(), machine, device.frame(), covers, lights);
         }
      }
      return lights;
   }

   private List<DrawnDevice> drawnDevicesOf(final RoomWiring wiring, final AltoFrames frames, int machine) {
      List<DrawnDevice> devices = new DeviceRack(frames.monitor(), devicesOnTheRackOf(machine), _page.rect()).devices();
      for (final AltoDevice device : devicesOnTheFloorOf(wiring, machine)) {
         devices.add(new TridentPlace(frames).drawn(device));
      }
      for (final AltoDevice device : firstDrivesDrawnIn(AltoPortrait.WHOLE, wiring, machine)) {
         devices.add(DrawnDevice.namedInside(device, AltoDrawing.firstDriveIn(frames.base(), !devicesInTheCabinetOf(machine).isEmpty())));
      }
      for (final AltoDevice device : devicesInTheCabinetOf(machine)) {
         devices.add(DrawnDevice.namedInside(device, AltoDrawing.secondDriveIn(frames.base())));
      }
      for (final AltoDevice device : firstDrivesDrawnIn(AltoPortrait.WITH_KEYBOARD, wiring, machine)) {
         devices.add(new DriveUnderTheDesk(frames, device).drawn());
      }
      if (RoomStage.hasDover(wiring, machine)) {
         devices.add(doverPlaceOf(frames).drawn(GlobalMembersRoomStage.DOVER));
      }
      return devices;
   }

   private List<HelpPlace> helpPlacesOfTheDevices() {
      ArrayList<HelpPlace> places = new ArrayList<>();
      final RoomWiring     wiring = wiringAt(_stop);
      if (!drawsAltosAt(_stop) || !wiring.hasDrawnDevices()) {
         return places;
      }
      final ScreenPlacement placed = placement();
      for (int machine : placed.machines()) {
         for (final DrawnDevice device : drawnDevicesOf(wiring, placed.framesOf(machine), machine)) {
            if (device.device().fitsOnARack()) {
               places.add(HelpPlace.deviceAt(device.device(), machine, device.withItsName()));
            }
         }
      }
      return places;
   }

   private List<HelpPlace> helpPlacesOfTheAltos() {
      ArrayList<HelpPlace> places = new ArrayList<>();
      if (!drawsAltosAt(_stop)) {
         return places;
      }
      final RoomWiring      wiring = wiringAt(_stop);
      final ScreenPlacement placed = placement();
      for (int machine : placed.machines()) {
         final AltoFrames frames = placed.framesOf(machine);
         if (RoomStage.hasDover(wiring, machine)) {
            places.add(HelpPlace.deviceAt(GlobalMembersRoomStage.DOVER, machine, doverPlaceOf(frames).besideTheAlto()));
         }
         if (_portrait == AltoPortrait.WHOLE) {
            places.add(HelpPlace
                  .deviceAt(_wiring.firstDriveOf(machine), machine,
                            AltoDrawing.firstDriveIn(frames.base(), wiring.hasDrawnDevices() && !devicesInTheCabinetOf(machine).isEmpty())));
         }
         for (final AltoDevice device : firstDrivesDrawnIn(AltoPortrait.WITH_KEYBOARD, wiring, machine)) {
            places.add(HelpPlace.driveUnderTheDesk(new DriveUnderTheDesk(frames, device).drawn(), frames.body()));
         }
         places.add(HelpPlace.mouseIn(frames.body()));
         places.add(HelpPlace.keyboardIn(frames.body()));
      }
      return places;
   }

   private static boolean showsTheHardware(RoomStop stop) {
      return stop != RoomStop.ALONE;
   }

   private boolean showsTheWholeRoom(RoomStop stop) {
      return stop == RoomStop.OVERVIEW || (isRoomOfOne() && stop != RoomStop.ALONE);
   }

   private double zoomWith(final RoomWiring wiring) {
      return placementWith(wiring, isRoomOfOne() ? RoomStop.FILL : RoomStop.OVERVIEW).zoom();
   }

   private boolean hasSpaceFor(final RoomWiring wiring) {
      final double wired = zoomWith(wiring);
      final double plain = zoomWith(RoomWiring.none());
      return wired >= RoomStage.LEAST_WIRED_SIZE * plain && (_page.hasWholePixelsAt(wired) || !_page.hasWholePixelsAt(plain));
   }

   private RoomWiring roomiestWiring() {
      if (_portrait != AltoPortrait.SCREEN) {
         return _wiring.withDrawnDevices();
      }
      final RoomWiring beside = _wiring.withDevicesBeside();
      return hasSpaceFor(_wiring) || zoomWith(_wiring) >= zoomWith(beside) ? _wiring : beside;
   }

   private boolean drawsAltosAt(RoomStop stop) {
      return RoomStage.showsTheHardware(stop) && _portrait != AltoPortrait.SCREEN;
   }

   private boolean isInTheCabinet(final AltoDevice device) {
      return _portrait == AltoPortrait.WHOLE && device.kind() == DeviceKind.SECOND_DIABLO;
   }

   private List<AltoDevice> devicesDrawnWith(int machine, boolean isInTheirCabinet) {
      ArrayList<AltoDevice> devices = new ArrayList<>();
      if (_wiring.isEmpty()) {
         return devices;
      }
      for (final AltoDevice device : _wiring.devicesOf(machine)) {
         if (device.fitsOnARack() && !isOnTheFloor(device) && isInTheCabinet(device) == isInTheirCabinet) {
            devices.add(device);
         }
      }
      return devices;
   }

   private List<AltoDevice> devicesInTheCabinetOf(int machine) {
      return devicesDrawnWith(machine, true);
   }

   private List<AltoDevice> devicesOnTheRackOf(int machine) {
      return devicesDrawnWith(machine, false);
   }

   private RoomWiring wiringAt(RoomStop stop) {
      return RoomStage.showsTheHardware(stop) && isWiringShown() ? roomiestWiring() : RoomWiring.none();
   }

   private RoomSchematic schematicOf(final RoomWiring wiring, final ScreenPlacement placement, RoomStop stop) {
      return new RoomSchematic(pageAt(stop).rect(), placement, wiring);
   }

   private boolean reachesThePanelButton(final RoomWiring wiring, final ScreenPlacement placement, RoomStop stop) {
      final PageRect button = new PanelButton(pageAt(stop).rect()).frame();
      return placement.reaches(button) || schematicOf(wiring, placement, stop).reaches(button);
   }

   private ScreenPlacement placementIn(final AltoPage page, final List<AltoGroup> groups, final RowLanes lanes, RoomStop stop) {
      final boolean isOneInAGroup = isRoomOfOne() && (groups.get(0).isLargerThan(page.alto()) || groups.get(0).spreads());
      switch (stop) {
      case OVERVIEW:
         return new OverviewArrangement(page, groups, lanes, GlobalMembersRoomStage.FILLING).placement();
      case WHOLE_PIXELS:
         if (isOneInAGroup) {
            return new OverviewArrangement(page, groups, lanes, GlobalMembersRoomStage.WHOLE).placement();
         }
         return new FocusArrangement(page, groups, _focused, lanes, scalingAtWholePixels(page, groups, lanes)).placement();
      case FILL:
         if (isOneInAGroup) {
            return new OverviewArrangement(page, groups, lanes, GlobalMembersRoomStage.FILLING).placement();
         }
         return new FocusArrangement(page, groups, _focused, lanes, GlobalMembersRoomStage.FILLING).placement();
      case ALONE:
         return new AloneArrangement(page, _focused).placement();
      }
      throw new RuntimeException("unknown stop of the room");
   }

   private boolean growsAtWholePixels(final AltoPage page, final List<AltoGroup> groups, final RowLanes lanes) {
      return isRoomOfOne() || new FocusArrangement(page, groups, _focused, lanes, GlobalMembersRoomStage.WHOLE).placement()
            .zoom() >= RoomStage.LEAST_FOCUS_GROWTH * new OverviewArrangement(page, groups, lanes, GlobalMembersRoomStage.FILLING).placement().zoom();
   }

   private ScreenScaling scalingAtWholePixels(final AltoPage page, final List<AltoGroup> groups, final RowLanes lanes) {
      if (growsAtWholePixels(page, groups, lanes)) {
         return GlobalMembersRoomStage.WHOLE;
      }
      return GlobalMembersRoomStage.FILLING;
   }

   private boolean hasStop(int stop) {
      final RoomStop first = isRoomOfOne() ? RoomStop.WHOLE_PIXELS : RoomStop.OVERVIEW;
      return stop >= first.getValue() && stop <= RoomStop.ALONE.getValue();
   }

   private boolean step(int direction) {
      final ScreenPlacement shown = placement();
      for (int stop = _stop.getValue() + direction; hasStop(stop); stop += direction) {
         if (!placementAt(RoomStop.forValue(stop)).hasTheScreensOf(shown)) {
            stopAt(RoomStop.forValue(stop));
            return true;
         }
      }
      return false;
   }

   private void stopAt(RoomStop stop) {
      if (stop == RoomStop.OVERVIEW) {
         showOverview();
         return;
      }
      if (stop == RoomStop.ALONE) {
         _stopBeforeAlone = _stop;
      }
      _stop = stop;
   }

   private boolean moveFocus(int machine) {
      if (_focused != null && _focused == machine) {
         return false;
      }
      _focused = machine;
      _focus.focus(machine);
      return true;
   }

   public RoomStage(MachineFocus focus, int machines, final PageSize alto) {
      _focus           = focus;
      _machines        = machines;
      _page            = new AltoPage(GlobalMembersRoomStage.NO_PAGE, alto, 1);
      _window          = _page;
      _stop            = machines == 1 ? RoomStop.FILL : RoomStop.OVERVIEW;
      _stopBeforeAlone = _stop;
      _focused         = 0;
      _hasPanelButton  = false;
      _wiring          = RoomWiring.none();
      _showsWiring     = true;
      _portrait        = AltoPortrait.SCREEN;
      _power           = new ArrayList<>();
      for (int machine = 0; machine < machines; machine++) {
         _power.add(true);
      }
   }

   // public RoomStage(final RoomStage unused1) { /* no implementation */ }

   // public final RoomStage operator=(final RoomStage unused1) { /* no implementation */ }

   public final void resize(final PageRect page, final PageRect window, double pixelsPerPoint) {
      _page   = new AltoPage(page, _page.alto(), pixelsPerPoint).withTitleBars(_page.titleBars());
      _window = new AltoPage(window, _page.alto(), pixelsPerPoint).withTitleBars(_page.titleBars());
   }

   public final void showTitleBars(boolean shown) {
      final TitleBars titleBars = shown ? TitleBars.shown() : TitleBars.hidden();
      _page   = _page.withTitleBars(titleBars);
      _window = _window.withTitleBars(titleBars);
   }

   public final void showPanelButton(boolean shown) {
      _hasPanelButton = shown;
   }

   public final void wire(final RoomWiring wiring) {
      _wiring = wiring;
   }

   public final boolean isWired() {
      return !_wiring.isEmpty();
   }

   public final boolean isWiringShown() {
      return isWired() && _showsWiring;
   }

   public final void showWiring(boolean shown) {
      _showsWiring = shown;
   }

   public final void showPower(int machine, boolean isOn) {
      _power.set(SharedConversions.toIndex(machine), isOn);
   }

   public final void drawAltosAs(AltoPortrait portrait) {
      _portrait = portrait;
   }

   public final void choosePortrait(AltoPortrait portrait) {
      drawAltosAs(portrait);
      if (portrait != AltoPortrait.SCREEN && !showsTheWholeRoom(_stop)) {
         stopAt(isRoomOfOne() ? _stopBeforeAlone : RoomStop.OVERVIEW);
      }
   }

   public final boolean hasNamesOnTheMonitors() {
      return drawsAltosAt(_stop);
   }

   public final List<DrawnBox> drawing() {
      ArrayList<DrawnBox> boxes = new ArrayList<>();
      if (!drawsAltosAt(_stop)) {
         return boxes;
      }
      final ScreenPlacement placed  = placement();
      final RoomWiring      wiring  = wiringAt(_stop);
      final boolean         isWired = wiring.hasDrawnDevices();
      for (int machine : placed.machines()) {
         if (RoomStage.hasDover(wiring, machine)) {
            RoomStage.addWithShadows(doverPlaceOf(placed.framesOf(machine)).boxes(stateOfTheDevicesOf(machine)), placed.framesOf(machine), boxes);
         }
         if (!devicesOnTheFloorOf(wiring, machine).isEmpty()) {
            RoomStage.addWithShadows(new TridentPlace(placed.framesOf(machine)).boxes(stateOfTheDevicesOf(machine)), placed.framesOf(machine), boxes);
         }
      }
      for (int machine : placed.machines()) {
         final AltoFrames     frames = placed.framesOf(machine);
         List<DrawnBox>       pieces = AltoDrawing
               .of(_portrait, _page.alto(), isWired && !devicesInTheCabinetOf(machine).isEmpty(), stateOfTheFirstDriveOf(machine))
               .boxesIn(frames.body());
         final List<DrawnBox> rack   = new DeviceRack(frames.monitor(), isWired ? devicesOnTheRackOf(machine) : new ArrayList<>(), _page.rect())
               .boxes(stateOfTheDevicesOf(machine));
         pieces.addAll(rack);
         RoomStage.addWithShadows(pieces, frames, boxes);
      }
      return boxes;
   }

   public final List<DrawnDevice> drawnDevices() {
      ArrayList<DrawnDevice> devices = new ArrayList<>();
      final RoomWiring       wiring  = wiringAt(_stop);
      if (!drawsAltosAt(_stop) || !wiring.hasDrawnDevices()) {
         return devices;
      }
      final ScreenPlacement placed = placement();
      for (int machine : placed.machines()) {
         final List<DrawnDevice> ofIt = drawnDevicesOf(wiring, placed.framesOf(machine), machine);
         devices.addAll(ofIt);
      }
      return devices;
   }

   public final List<DeviceLight> lights() {
      final RoomSchematic drawn  = schematic();
      List<DeviceLight>   lights = drawsAltosAt(_stop) ? lightsOfTheDrawing() : drawn.lights();
      for (final DeviceLight light : drawn.transceiverLights()) {
         lights.add(light);
      }
      return lights;
   }

   public final List<PrintedSheets> printedSheets() {
      if (!drawsAltosAt(_stop)) {
         return schematic().printedSheets();
      }
      ArrayList<PrintedSheets> sheets = new ArrayList<>();
      final RoomWiring         wiring = wiringAt(_stop);
      if (!wiring.hasDrawnDevices()) {
         return sheets;
      }
      final ScreenPlacement placed = placement();
      for (int machine : placed.machines()) {
         final AltoFrames frames = placed.framesOf(machine);
         for (final DrawnDevice device : drawnDevicesOf(wiring, frames, machine)) {
            if (wiring.countsSheetsOn(device.device(), machine)) {
               sheets.add(RoomStage.hasDover(wiring, machine) ? PrintedSheets.ofADover(machine, doverPlaceOf(frames).frame())
                     : PrintedSheets.ofAHyType(machine, device.frame()));
            }
         }
      }
      return sheets;
   }

   public final List<TypingPlace> typingPlaces() {
      ArrayList<TypingPlace> places = new ArrayList<>();
      if (!drawsAltosAt(_stop) || !wiringAt(_stop).hasDrawnDevices()) {
         return places;
      }
      final ScreenPlacement placed = placement();
      for (int machine : placed.machines()) {
         final PageRect monitor = placed.framesOf(machine).monitor();
         double         ceiling = monitor.minY();
         for (final DrawnDevice device : new DeviceRack(monitor, devicesOnTheRackOf(machine), _page.rect()).devices()) {
            if (device.device().kind() == DeviceKind.HYTYPE) {
               places.add(new TypingPlace(machine, device.frame(), ceiling));
            }
            ceiling = device.name().maxY();
         }
      }
      return places;
   }

   public final List<HelpPlace> helpPlaces() {
      List<HelpPlace>       places    = schematic().helpPlaces();
      final List<HelpPlace> ofDevices = helpPlacesOfTheDevices();
      final List<HelpPlace> ofAltos   = helpPlacesOfTheAltos();
      places.addAll(ofDevices);
      places.addAll(ofAltos);
      return places;
   }

   public final RoomSchematic schematic() {
      return schematicOf(wiringAt(_stop), placement(), _stop);
   }

   public final PageRect panelButton() {
      return new PanelButton(pageAt(_stop).rect()).frame();
   }

   public final ScreenPlacement placement() {
      return placementAt(_stop);
   }

   public final PageRect cardOf(int machine, final PageSize card) {
      final PageRect frame = placement().framesOf(machine).monitor();
      final PageRect page  = pageAt(_stop).rect();
      final double   left  = Math.max(page.minX(), Math.min(frame.minX() + RoomStage.CARD_INSET, page.maxX() - card.width() - RoomStage.CARD_INSET));
      final double   top   = Math.max(page.minY(), Math.min(frame.minY() + RoomStage.CARD_INSET, page.maxY() - card.height() - RoomStage.CARD_INSET));
      return new PageRect(new PagePoint(left, top), card);
   }

   public final RoomStop stop() {
      return _stop;
   }

   public final boolean tap(final PagePoint point) {
      final Integer tapped = placement().machineAt(point);
      return tapped != null && focus(tapped);
   }

   public final boolean focus(int machine) {
      return hasMachine(machine) && moveFocus(machine);
   }

   public final boolean spread(final PagePoint point) {
      if (_stop != RoomStop.OVERVIEW) {
         return step(GlobalMembersRoomStage.APART);
      }
      final Integer machine = placement().machineAt(point);
      if (machine == null) {
         return false;
      }
      moveFocus(machine);
      stopAt(RoomStop.WHOLE_PIXELS);
      return true;
   }

   public final boolean pinch() {
      return _stop != RoomStop.OVERVIEW && step(GlobalMembersRoomStage.TOGETHER);
   }

   public final boolean turn(PinchTurn turn, final PagePoint point) {
      switch (turn) {
      case NONE:
         return false;
      case APART:
         return spread(point);
      case TOGETHER:
         return pinch();
      }
      return false;
   }

   public final void toggleAlone(int machine) {
      if (_stop == RoomStop.ALONE) {
         stopAt(_stopBeforeAlone);
         return;
      }
      moveFocus(machine);
      stopAt(RoomStop.ALONE);
   }

   public final void showOverview() {
      if (isRoomOfOne()) {
         return;
      }
      _stop = RoomStop.OVERVIEW;
   }

   public final boolean isTheLargest(int machine) {
      return _focused != null && _focused == machine && _stop != RoomStop.OVERVIEW;
   }

   public final boolean canEnlarge() {
      return _stop != RoomStop.ALONE;
   }

   public final boolean canReduce(int machine) {
      return isTheLargest(machine) && (_stop == RoomStop.ALONE || !isRoomOfOne());
   }

   public final void enlarge(int machine) {
      if (!hasMachine(machine) || !canEnlarge()) {
         return;
      }
      final boolean  wasTheLargest = isTheLargest(machine);
      final RoomStop before        = _stop;
      final double   width         = placement().frameOf(machine).width();
      moveFocus(machine);
      if (!wasTheLargest) {
         stopAt(RoomStop.FILL);
      }
      if (wasTheLargest || placement().frameOf(machine).width() <= width) {
         stopAt(before);
         stopAt(RoomStop.ALONE);
      }
   }

   public final void reduce() {
      stopAt(_stop == RoomStop.ALONE ? _stopBeforeAlone : RoomStop.OVERVIEW);
   }

   public final Integer focused() {
      return _focused;
   }

   public void dispose() {
   }

}
