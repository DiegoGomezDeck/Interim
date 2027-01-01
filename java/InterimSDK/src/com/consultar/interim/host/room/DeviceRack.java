package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class DeviceRack {

   private static final double MONITOR_WIDTH     = 310;
   private static final double LEFT              = 1;
   private static final double WIDTH             = 88;
   private static final double WIDEST_IN_A_SHELF = 80;
   private static final double HEIGHT            = 322;
   private static final double GAP               = 6;
   private static final double SHELF             = 1.6;
   private static final double EDGE_OF_A_MONITOR = 10;
   private static final double LARGEST_NAME      = 12;
   private static final double ABOVE_A_NAME      = 1;
   private static final double MOST_FOR_NAMES    = 0.85;
   private static final double WIRE              = 2;
   private static final double HALO              = 1;
   private static final double WIRE_ABOVE        = 14;
   private static final double WIRE_IN_A_DEVICE  = 8;
   private static final double WIRE_IN_A_SHELF   = 2;
   private static final double INTO_THE_MONITOR  = 2;

   private PageRect              _monitor;
   private PageRect              _page;
   private ArrayList<AltoDevice> _devices;
   private double                _unit;
   private DeviceLetters         _letters;
   private double                _scale;

   private static double ownWidthOf(DeviceKind kind) {
      switch (kind) {
      case TRIDENT_T300:
         return 84;
      case LOUDSPEAKER:
         return 86;
      case AUDIO_DAC:
         return 104;
      default:
         return 150;
      }
   }

   private double widthOf(final AltoDevice device) {
      return Math.min(DeviceRack.ownWidthOf(device.kind()), isFurniture() ? DeviceRack.WIDEST_IN_A_SHELF : DeviceRack.WIDTH) * _unit;
   }

   private double heightOf(final AltoDevice device) {
      return DeviceDrawing.of(device.kind()).heightFor(widthOf(device));
   }

   private double left() {
      return _monitor.maxX() + DeviceRack.LEFT * _unit;
   }

   private double bottom() {
      return _monitor.minY() + DeviceRack.HEIGHT * _unit;
   }

   private double laneOfAName() {
      return _letters.height() + DeviceRack.ABOVE_A_NAME;
   }

   private DeviceLetters lettersThatFit() {
      final double lane    = DeviceRack.MOST_FOR_NAMES * DeviceRack.HEIGHT * _unit / Math.max(1, SharedConversions.toInt(_devices.size()));
      final double highest = lane - DeviceRack.ABOVE_A_NAME - DrawnDevice.nameHeightFor(0);
      return new DeviceLetters(Math.min(highest, DeviceLetters.fitting(longestName(), DeviceRack.WIDTH * _unit, DeviceRack.LARGEST_NAME).size()));
   }

   private String longestName() {
      String longest = " ";
      for (final AltoDevice device : _devices) {
         longest = device.name().length() > longest.length() ? device.name() : longest;
      }
      return longest;
   }

   private PageRect nameUnder(final PageRect frame, final String name) {
      final double width = _letters.widthOf(name);
      final double left  = Math.max(frame.midX() - width / 2, _monitor.maxX() - DeviceRack.EDGE_OF_A_MONITOR * _unit);
      return new PageRect(Math.min(left, _page.maxX() - width), frame.maxY() + DeviceRack.ABOVE_A_NAME, width, _letters.height());
   }

   private double lane() {
      return isFurniture() ? DeviceRack.GAP * _unit : 0;
   }

   private double scaleThatFits() {
      double height = 0;
      for (final AltoDevice device : _devices) {
         height += heightOf(device);
      }
      final double free = DeviceRack.HEIGHT * _unit - lane() - laneOfAName() * SharedConversions.toInt(_devices.size());
      return Math.min(1.0, free / height);
   }

   private double heightOfAll() {
      double height = lane();
      for (final AltoDevice device : _devices) {
         height += heightOf(device) * _scale + laneOfAName();
      }
      return height;
   }

   private double leftOfTheWire() {
      final List<DrawnDevice> placed = devices();
      return isFurniture() ? left() + DeviceRack.WIRE_IN_A_SHELF * _unit : placed.get(0).frame().minX() + DeviceRack.WIRE_IN_A_DEVICE * _unit;
   }

   private double topOfTheWire() {
      final double top = bottom() - heightOfAll();
      return Math.max(_monitor.minY() + DeviceRack.HALO, top - DeviceRack.WIRE_ABOVE * _unit);
   }

   private List<PageRect> placesOfTheWires() {
      final List<DrawnDevice> placed = devices();
      final double            from   = _monitor.maxX() - DeviceRack.INTO_THE_MONITOR;
      final double            wire   = leftOfTheWire();
      final double            top    = topOfTheWire();
      ArrayList<PageRect>     places = new ArrayList<>();
      places.add(new PageRect(from, top, wire + DeviceRack.WIRE - from, DeviceRack.WIRE));
      places.add(new PageRect(wire, top, DeviceRack.WIRE, placed.get(placed.size() - 1).frame().midY() - top));
      for (final DrawnDevice device : placed) {
         places.add(new PageRect(wire, device.frame().midY(), device.frame().midX() - wire, DeviceRack.WIRE));
      }
      return places;
   }

   private DrawnDevice placedOver(final AltoDevice device, double floor) {
      final double   width  = widthOf(device) * _scale;
      final double   height = heightOf(device) * _scale;
      final PageRect frame  = new PageRect(left() + (DeviceRack.WIDTH * _unit - width) / 2, floor - height, width, height);
      return new DrawnDevice(device, frame, nameUnder(frame, device.name()),
            PackLabel.on(DeviceDrawing.of(device.kind()).glassIn(frame), device.pack()));
   }

   public DeviceRack(final PageRect monitor, final List<AltoDevice> devices, final PageRect page) {
      _monitor = monitor;
      _page    = page;
      _devices = new ArrayList<>(devices);
      _unit    = monitor.width() / DeviceRack.MONITOR_WIDTH;
      _letters = lettersThatFit();
      _scale   = 1;
      _scale   = scaleThatFits();
   }

   public final boolean isFurniture() {
      return _devices.size() > 1;
   }

   public final List<DrawnDevice> devices() {
      ArrayList<DrawnDevice> placed = new ArrayList<>();
      double                 floor  = bottom() - heightOfAll() + lane();
      for (final AltoDevice device : _devices) {
         floor += heightOf(device) * _scale;
         placed.add(placedOver(device, floor));
         floor += laneOfAName();
      }
      return placed;
   }

   public final List<DrawnBox> wires() {
      ArrayList<DrawnBox> wires = new ArrayList<>();
      if (_devices.isEmpty()) {
         return wires;
      }
      final List<PageRect> places = placesOfTheWires();
      for (final PageRect wire : places) {
         wires.add(new DrawnBox(new PageRect(wire.minX() - DeviceRack.HALO, wire.minY() - DeviceRack.HALO, wire.width() + 2 * DeviceRack.HALO,
               wire.height() + 2 * DeviceRack.HALO), 0, DrawingColors.WHITE, 0));
      }
      for (final PageRect wire : places) {
         wires.add(new DrawnBox(wire, 0, DrawingColors.INK, 0));
      }
      return wires;
   }

   public final List<DrawnBox> boxes(DeviceState state) {
      ArrayList<DrawnBox> boxes = new ArrayList<>();
      if (isFurniture()) {
         boxes.add(new DrawnBox(new PageRect(left(), bottom() - heightOfAll(), DeviceRack.WIDTH * _unit, heightOfAll()), 3 * _unit,
               DrawingColors.SHADE, GlobalMembersDeviceRack.OUTLINE));
      }
      for (final DrawnBox wire : wires()) {
         boxes.add(wire);
      }
      for (final DrawnDevice device : devices()) {
         if (isFurniture()) {
            boxes.add(new DrawnBox(new PageRect(left(), device.frame().maxY(), DeviceRack.WIDTH * _unit, DeviceRack.SHELF * _unit), 0,
                  DrawingColors.INK, 0));
         }
         for (final DrawnBox box : DeviceDrawing.of(device.device().kind(), state).boxesIn(device.frame())) {
            boxes.add(box);
         }
      }
      return boxes;
   }

   public void dispose() {
   }

}
