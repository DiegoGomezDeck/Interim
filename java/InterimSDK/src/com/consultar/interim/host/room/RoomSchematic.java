package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class RoomSchematic {

   private static final double MARGIN             = 3;
   private static final double CABLE              = 4;
   private static final double INSULATION         = 1;
   private static final double CABLE_ABOVE        = 10;
   private static final double PAST_THE_ALTO      = 8;
   private static final double OFF_THE_ONE_BESIDE = 2;
   private static final double DROP               = 2;
   private static final double TRANSCEIVER        = 12;
   private static final double TRANSCEIVER_CORNER = 3;
   private static final double TRANSCEIVER_LAMP   = 8;
   private static final double TERMINATOR         = 16;
   private static final double DEVICE_CORNER      = 8;
   private static final double HALO               = 1;
   private static final double EDGE               = 2;
   private static final double NAME_WIDTH         = 70;
   private static final double NAME_HEIGHT        = 16;
   private static final double NAME_GAP           = 3;
   private static final int    INK                = 0x121417;
   private static final int    WHITE              = 0xffffff;

   private final PageRect        _page;
   private final ScreenPlacement _placement;
   private final RoomWiring      _wiring;
   private final CableLevels     _levels;

   private List<Integer> machinesShown() {
      ArrayList<Integer> machines = new ArrayList<>();
      for (int machine : _placement.machines()) {
         if (machine < _wiring.machines()) {
            machines.add(machine);
         }
      }
      return machines;
   }

   private List<List<Integer>> machinesByRow() {
      ArrayList<List<Integer>> rows = new ArrayList<>();
      for (final List<Integer> row : _levels.rows()) {
         ArrayList<Integer> onTheCable = new ArrayList<>();
         for (int machine : row) {
            if (_wiring.isOnTheCable(machine)) {
               onTheCable.add(machine);
            }
         }
         if (!onTheCable.isEmpty()) {
            rows.add(new ArrayList<>(onTheCable));
         }
      }
      return rows;
   }

   private boolean hasTheCableBelow() {
      for (int machine : machinesShown()) {
         if (_levels.runsBelow(machine)) {
            return true;
         }
      }
      return false;
   }

   private double cableOver(int machine) {
      return _levels.levelOf(machine);
   }

   private double startOf(int machine) {
      return Math.min(_placement.framesOf(machine).monitor().minX(), _placement.titleOf(machine).minX());
   }

   private double endOf(int machine) {
      return Math.max(_placement.framesOf(machine).monitor().maxX(), _placement.titleOf(machine).maxX());
   }

   private double startForItsName() {
      return firstTransceiver().minX() - RoomSchematic.NAME_GAP - RoomSchematic.NAME_WIDTH - RoomSchematic.NAME_GAP - RoomSchematic.TERMINATOR;
   }

   private PageRect firstTransceiver() {
      final ArrayList<Integer> row   = new ArrayList<>(machinesByRow().get(0));
      int                      first = row.get(0);
      for (int machine : row) {
         first = startOf(machine) < startOf(first) ? machine : first;
      }
      return transceiverOf(first);
   }

   private double insideThePage(double x) {
      return Math.max(_page.minX() + RoomSchematic.MARGIN, Math.min(x, _page.maxX() - RoomSchematic.MARGIN));
   }

   private List<PageRect> cableRows() {
      ArrayList<PageRect> rows = new ArrayList<>();
      for (final List<Integer> row : machinesByRow()) {
         double start = rows.isEmpty() ? startForItsName() : _page.maxX();
         double end   = _page.minX();
         for (int machine : row) {
            start = Math.min(start, startOf(machine));
            end   = Math.max(end, endOf(machine));
         }
         rows.add(new PageRect(insideThePage(start), cableOver(row.get(0)), insideThePage(end) - insideThePage(start), RoomSchematic.CABLE));
      }
      return rows;
   }

   private PageRect aroundTheAltos() {
      final boolean hasOneBeside = hasTheCableBelow();
      double        left         = hasOneBeside ? _page.maxX() : startForItsName();
      double        right        = _page.minX();
      double        beside       = _page.minX();
      for (int machine : machinesShown()) {
         final PageRect group = _placement.framesOf(machine).group();
         if (_levels.runsBelow(machine)) {
            beside = Math.max(beside, Math.max(endOf(machine), group.maxX()) + RoomSchematic.OFF_THE_ONE_BESIDE);
         }
         else {
            left = Math.min(left, Math.min(startOf(machine), group.minX()) - RoomSchematic.PAST_THE_ALTO - RoomSchematic.CABLE);
         }
         right = Math.max(right, Math.max(endOf(machine), group.maxX()) + RoomSchematic.PAST_THE_ALTO + RoomSchematic.CABLE);
      }
      for (final PlacedDevice device : devices()) {
         right = Math.max(right, device.frame().maxX() + RoomSchematic.PAST_THE_ALTO + RoomSchematic.CABLE);
      }
      left = Math.max(left, beside);
      return new PageRect(insideThePage(left), _page.minY(), insideThePage(right) - insideThePage(left), _page.height());
   }

   private CableRoute route() {
      return _wiring.hasCable() ? new CableRoute(cableRows(), aroundTheAltos(), !hasTheCableBelow()) : new CableRoute(new ArrayList<>(), _page, true);
   }

   private List<Integer> machinesOnTheCable() {
      ArrayList<Integer> machines = new ArrayList<>();
      for (int machine : machinesShown()) {
         if (_wiring.isOnTheCable(machine)) {
            machines.add(machine);
         }
      }
      return machines;
   }

   private PageRect transceiverOf(int machine) {
      return new PageRect(_placement.framesOf(machine).monitor().midX() - RoomSchematic.TRANSCEIVER / 2,
            cableOver(machine) + (RoomSchematic.CABLE - RoomSchematic.TRANSCEIVER) / 2, RoomSchematic.TRANSCEIVER, RoomSchematic.TRANSCEIVER);
   }

   private List<PageRect> cableWithItsTerminators() {
      List<PageRect> pieces = cable();
      for (final PageRect terminator : terminators()) {
         pieces.add(terminator);
      }
      return pieces;
   }

   private List<PlacedDevice> devicesOf(int machine) {
      ArrayList<PlacedDevice> placed = new ArrayList<>();
      if (_wiring.hasDrawnDevices()) {
         return placed;
      }
      final List<AltoDevice> devices = _wiring.devicesOf(machine);
      for (int place = 0; place < devices.size(); place++) {
         placed.add(new PlacedDevice(devices.get(place), _placement.framesOf(machine), SharedConversions.toInt(place),
               SharedConversions.toInt(devices.size()), _wiring.hasDevicesBeside()));
      }
      return placed;
   }

   private List<PageRect> coversOfTheWaves() {
      ArrayList<PageRect> covers = new ArrayList<>();
      for (final PlacedDevice device : devices()) {
         covers.add(device.icon());
         if (device.hasName()) {
            covers.add(device.plate());
         }
      }
      for (int machine : machinesShown()) {
         covers.add(_placement.framesOf(machine).screen());
      }
      return covers;
   }

   private static PageRect grown(final PageRect rect, double by) {
      return new PageRect(rect.minX() - by, rect.minY() - by, rect.width() + 2 * by, rect.height() + 2 * by);
   }

   private static List<PageRect> uncovered(final List<PageRect> lines, final PageRect cover) {
      ArrayList<PageRect> parts = new ArrayList<>();
      for (final PageRect line : lines) {
         if (!line.meets(cover)) {
            parts.add(line);
            continue;
         }
         if (line.minX() < cover.minX()) {
            parts.add(new PageRect(line.minX(), line.minY(), cover.minX() - line.minX(), line.height()));
         }
         if (line.maxX() > cover.maxX()) {
            parts.add(new PageRect(cover.maxX(), line.minY(), line.maxX() - cover.maxX(), line.height()));
         }
      }
      return parts;
   }

   private static DrawnBox haloOf(final PageRect rect, double corner) {
      return new DrawnBox(RoomSchematic.grown(rect, RoomSchematic.HALO), corner, RoomSchematic.WHITE, 0);
   }

   private static void addLines(final List<PageRect> lines, List<DrawnBox> boxes) {
      for (final PageRect line : lines) {
         boxes.add(RoomSchematic.haloOf(line, 0));
      }
      for (final PageRect line : lines) {
         boxes.add(new DrawnBox(line, 0, RoomSchematic.INK, 0));
      }
   }

   private static void addEdged(final PageRect rect, double corner, List<DrawnBox> boxes) {
      boxes.add(RoomSchematic.haloOf(rect, corner + RoomSchematic.HALO));
      boxes.add(new DrawnBox(rect, corner, RoomSchematic.WHITE, RoomSchematic.EDGE));
   }

   public RoomSchematic(final PageRect page, final ScreenPlacement placement, final RoomWiring wiring) {
      _page      = page;
      _placement = placement;
      _wiring    = wiring;
      _levels    = new CableLevels(placement, RoomSchematic.CABLE_ABOVE + RoomSchematic.CABLE);
   }

   public final List<PageRect> cable() {
      return route().pieces();
   }

   public final List<PageRect> signalLine() {
      ArrayList<PageRect> lines = new ArrayList<>();
      for (final PageRect piece : cable()) {
         lines.add(RoomSchematic.grown(piece, -RoomSchematic.INSULATION));
      }
      for (final PageRect terminator : terminators()) {
         lines = new ArrayList<>(RoomSchematic.uncovered(lines, terminator));
      }
      for (final PageRect transceiver : transceivers()) {
         lines = new ArrayList<>(RoomSchematic.uncovered(lines, RoomSchematic.grown(transceiver, RoomSchematic.HALO)));
      }
      return lines;
   }

   public final List<PageRect> cableName() {
      if (!_wiring.hasCable()) {
         return new ArrayList<>();
      }
      return new ArrayList<>(Arrays.asList(new PageRect(cable().get(0).minX() + RoomSchematic.TERMINATOR + RoomSchematic.NAME_GAP,
            firstTransceiver().minY() - RoomSchematic.NAME_HEIGHT, RoomSchematic.NAME_WIDTH, RoomSchematic.NAME_HEIGHT)));
   }

   public final List<PageRect> drops() {
      ArrayList<PageRect> drops = new ArrayList<>();
      for (int machine : machinesOnTheCable()) {
         drops.add(new PageRect(_placement.framesOf(machine).monitor().midX() - RoomSchematic.DROP / 2, cableOver(machine), RoomSchematic.DROP,
               _placement.topOf(machine) - cableOver(machine)));
      }
      return drops;
   }

   public final List<PageRect> transceivers() {
      ArrayList<PageRect> transceivers = new ArrayList<>();
      for (int machine : machinesOnTheCable()) {
         transceivers.add(transceiverOf(machine));
      }
      return transceivers;
   }

   public final List<PageRect> terminators() {
      return route().terminators(RoomSchematic.TERMINATOR);
   }

   public final List<PlacedDevice> devices() {
      ArrayList<PlacedDevice> placed = new ArrayList<>();
      for (int machine : machinesShown()) {
         final List<PlacedDevice> devices = devicesOf(machine);
         placed.addAll(devices);
      }
      return placed;
   }

   public final List<DrawnBox> boxes() {
      ArrayList<DrawnBox> boxes = new ArrayList<>();
      RoomSchematic.addLines(drops(), boxes);
      RoomSchematic.addLines(cableWithItsTerminators(), boxes);
      for (final PageRect transceiver : transceivers()) {
         RoomSchematic.addEdged(transceiver, RoomSchematic.TRANSCEIVER_CORNER, boxes);
      }
      for (final PlacedDevice device : devices()) {
         RoomSchematic.addLines(new ArrayList<>(Arrays.asList(device.wire())), boxes);
         RoomSchematic.addEdged(device.icon(), RoomSchematic.DEVICE_CORNER, boxes);
      }
      return boxes;
   }

   public final List<DeviceLight> lights() {
      ArrayList<DeviceLight> lights = new ArrayList<>();
      final List<PageRect>   covers = coversOfTheWaves();
      for (int machine : machinesShown()) {
         for (final PlacedDevice device : devicesOf(machine)) {
            final int      light = AltoLights.indexOf(device.device());
            final PageRect icon  = device.icon();
            if (AltoLights.isSound(light)) {
               lights.add(new DeviceLight(machine, light, device.lamp(), new SoundWaves(icon, new PagePoint(icon.midX(), icon.midY()), covers)));
            }
            else if (light != AltoLights.NONE) {
               lights.add(new DeviceLight(machine, light, device.lamp()));
            }
         }
      }
      return lights;
   }

   public final List<DeviceLight> transceiverLights() {
      ArrayList<DeviceLight> lights = new ArrayList<>();
      for (int machine : machinesOnTheCable()) {
         final PageRect transceiver = transceiverOf(machine);
         lights.add(new DeviceLight(machine, AltoLights.TRANSCEIVER, new PageRect(transceiver.midX() - RoomSchematic.TRANSCEIVER_LAMP / 2,
               transceiver.midY() - RoomSchematic.TRANSCEIVER_LAMP / 2, RoomSchematic.TRANSCEIVER_LAMP, RoomSchematic.TRANSCEIVER_LAMP)));
      }
      return lights;
   }

   public final List<HelpPlace> helpPlaces() {
      ArrayList<HelpPlace> places = new ArrayList<>();
      for (final PageRect name : cableName()) {
         places.add(HelpPlace.ethernetAt(name));
      }
      for (int machine : machinesShown()) {
         for (final PlacedDevice device : devicesOf(machine)) {
            places.add(HelpPlace.deviceAt(device.device(), machine, device.frame()));
         }
      }
      return places;
   }

   public final List<PrintedSheets> printedSheets() {
      ArrayList<PrintedSheets> sheets = new ArrayList<>();
      for (int machine : machinesShown()) {
         for (final PlacedDevice device : devicesOf(machine)) {
            if (_wiring.countsSheetsOn(device.device(), machine)) {
               sheets.add(PrintedSheets.ofAnIcon(machine, device.icon()));
            }
         }
      }
      return sheets;
   }

   public final boolean reaches(final PageRect place) {
      for (final PlacedDevice device : devices()) {
         if (device.frame().meets(place)) {
            return true;
         }
      }
      return false;
   }

   public void dispose() {
   }

}
