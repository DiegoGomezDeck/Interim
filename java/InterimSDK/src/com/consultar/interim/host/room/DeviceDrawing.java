package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import java.util.ArrayList;
import java.util.List;

public class DeviceDrawing {

   private PageSize            _size;
   private ArrayList<DrawnBox> _boxes;
   private PageRect            _lamp;
   private PagePoint           _soundSource;
   private PageRect            _glass;

   private DeviceDrawing(final PageSize size) {
      _size        = size;
      _boxes       = new ArrayList<>();
      _lamp        = new PageRect(0, 0, 0, 0);
      _soundSource = new PagePoint(size.width() / 2, size.height() / 2);
      _glass       = new PageRect(0, 0, 0, 0);
   }

   private static DeviceDrawing audioDAC() {
      DeviceDrawing drawing = new DeviceDrawing(new PageSize(150, 62));
      drawing.add(new PageRect(0, 0, 150, 62), 5, GlobalMembersDeviceDrawing.CHARCOAL, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.addKnobs(new PageRect(12, 14, 34, 34), 48, 2, GlobalMembersDeviceDrawing.CREAM);
      drawing.addLamp(new PagePoint(123, 31), 9);
      return drawing;
   }

   private static DeviceDrawing loudspeaker() {
      DeviceDrawing drawing = new DeviceDrawing(new PageSize(130, 190));
      drawing.add(new PageRect(0, 0, 130, 190), 10, GlobalMembersDeviceDrawing.CREAM, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(12, 12, 106, 166), 6, GlobalMembersDeviceDrawing.CHARCOAL, GlobalMembersDeviceDrawing.THIN);
      drawing.addKnobs(new PageRect(25, 24, 80, 80), 0, 1, GlobalMembersDeviceDrawing.GREY);
      drawing.add(new PageRect(47, 46, 36, 36), 18, GlobalMembersDeviceDrawing.INK, 0);
      drawing.addKnobs(new PageRect(45, 122, 40, 40), 0, 1, GlobalMembersDeviceDrawing.GREY);
      drawing.addLamp(new PagePoint(100, 160), 7);
      drawing._soundSource = new PagePoint(65, 64);
      return drawing;
   }

   private static DeviceDrawing dover(DeviceState state) {
      DeviceDrawing drawing = new DeviceDrawing(new PageSize(1987, 1054));
      drawing.add(new PageRect(390, 740, 1180, 300), 4, GlobalMembersDeviceDrawing.GREY, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(260, 95, 1400, 665), 8, GlobalMembersDeviceDrawing.METAL, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(280, 190, 690, 540), 4, GlobalMembersDeviceDrawing.BLUE, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(970, 190, 670, 540), 4, GlobalMembersDeviceDrawing.BLUE, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(248, 60, 1424, 70), 8, GlobalMembersDeviceDrawing.METAL, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(1390, 0, 250, 62), 8, GlobalMembersDeviceDrawing.METAL, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(1420, 18, 110, 26), 3, GlobalMembersDeviceDrawing.CHARCOAL, 0);
      drawing.addOwnLamp(new PageRect(1550, 20, 22, 22), 3, GlobalMembersDeviceDrawing.GREEN, state == DeviceState.READY);
      drawing.addOwnLamp(new PageRect(1582, 20, 22, 22), 3, GlobalMembersDeviceDrawing.RED, false);
      drawing.addBoxOfTheSheets();
      drawing.addBoxOfTheBlankPaper();
      return drawing;
   }

   private static DeviceDrawing hyType() {
      DeviceDrawing drawing = new DeviceDrawing(new PageSize(597, 302));
      drawing.add(new PageRect(150, 0, 300, 150), 2, GlobalMembersDeviceDrawing.KEY, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(20, 96, 560, 34), 14, GlobalMembersDeviceDrawing.CHARCOAL, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(0, 112, 597, 190), 18, GlobalMembersDeviceDrawing.CREAM, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(60, 128, 477, 46), 6, GlobalMembersDeviceDrawing.CHARCOAL, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(280, 136, 40, 30), 4, GlobalMembersDeviceDrawing.PACK, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(470, 230, 60, 22), 4, GlobalMembersDeviceDrawing.CHARCOAL, 0);
      drawing.add(new PageRect(540, 232, 18, 18), 3, GlobalMembersDeviceDrawing.RED, GlobalMembersDeviceDrawing.THIN);
      drawing.addLamp(new PagePoint(440, 241), 10);
      return drawing;
   }

   private static DeviceDrawing diablo(DeviceState state) {
      DeviceDrawing drawing = new DeviceDrawing(new PageSize(474, 134));
      drawing.add(new PageRect(0, 0, 474, 134), 3, GlobalMembersDeviceDrawing.CHARCOAL, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(0, 0, 20, 134), 2, GlobalMembersDeviceDrawing.METAL, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(454, 0, 20, 134), 2, GlobalMembersDeviceDrawing.METAL, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(20, 0, 434, 9), 0, GlobalMembersDeviceDrawing.METAL, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(20, 36, 434, 9), 0, GlobalMembersDeviceDrawing.METAL, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(20, 90, 434, 9), 0, GlobalMembersDeviceDrawing.METAL, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(34, 62, 406, 4), 2, DrawingColors.LINE, 0);
      drawing.add(new PageRect(42, 110, 30, 14), 4, GlobalMembersDeviceDrawing.KEY, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(100, 111, 62, 12), 1, DrawingColors.PLATE, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(105, 113, 8, 8), 4, GlobalMembersDeviceDrawing.RED, 0);
      drawing.addOwnLamp(new PageRect(324, 107, 20, 18), 2, DrawingColors.WHITE, state == DeviceState.EMPTY);
      drawing.addOwnLamp(new PageRect(352, 107, 20, 18), 2, GlobalMembersDeviceDrawing.YELLOW, state == DeviceState.READY);
      drawing.addOwnLamp(new PageRect(380, 107, 20, 18), 2, DrawingColors.ORANGE, false);
      drawing.addOwnLamp(new PageRect(408, 107, 20, 18), 2, GlobalMembersDeviceDrawing.RED, state != DeviceState.OFF);
      drawing.addLamp(new PagePoint(243, 117), 9);
      drawing.addGlass(new PageRect(20, 45, 434, 45));
      return drawing;
   }

   private static DeviceDrawing tridentT80(DeviceState state) {
      DeviceDrawing drawing = new DeviceDrawing(new PageSize(452, 267));
      drawing.add(new PageRect(0, 0, 452, 267), 6, GlobalMembersDeviceDrawing.CHARCOAL, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(8, 8, 436, 42), 3, GlobalMembersDeviceDrawing.BLUE, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(16, 64, 420, 192), 5, GlobalMembersDeviceDrawing.CREAM, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(28, 76, 396, 168), 3, GlobalMembersDeviceDrawing.BLUE, GlobalMembersDeviceDrawing.THIN);
      drawing.addButtons(new PageRect(50, 18, 20, 20), 24);
      drawing.addOwnLamp(new PageRect(310, 18, 20, 20), 1, GlobalMembersDeviceDrawing.GREEN, state == DeviceState.READY);
      drawing.add(new PageRect(350, 18, 20, 20), 1, GlobalMembersDeviceDrawing.INK, GlobalMembersDeviceDrawing.THIN);
      drawing.add(new PageRect(390, 18, 20, 20), 1, GlobalMembersDeviceDrawing.INK, GlobalMembersDeviceDrawing.THIN);
      drawing.addLamp(new PagePoint(250, 29), 11);
      drawing.addGlass(new PageRect(28, 76, 396, 168));
      return drawing;
   }

   private static DeviceDrawing tridentT300(DeviceState state) {
      DeviceDrawing drawing = new DeviceDrawing(new PageSize(507, 914));
      drawing.add(new PageRect(26, 870, 455, 44), 2, GlobalMembersDeviceDrawing.CHARCOAL, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(6, 120, 495, 760), 6, GlobalMembersDeviceDrawing.CREAM, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(0, 0, 507, 124), 14, GlobalMembersDeviceDrawing.BLUE, GlobalMembersDeviceDrawing.OUTLINE);
      drawing.add(new PageRect(30, 150, 447, 300), 4, GlobalMembersDeviceDrawing.BLUE, GlobalMembersDeviceDrawing.THIN);
      drawing.addButtons(new PageRect(56, 80, 26, 26), 34);
      drawing.addOwnLamp(new PageRect(214, 80, 26, 26), 1, GlobalMembersDeviceDrawing.GREEN, state == DeviceState.READY);
      for (int vent = 0; vent < 8; vent++) {
         drawing.add(new PageRect(66, 500 + vent * 40, 375, 14), 0, GlobalMembersDeviceDrawing.INK, 0);
      }
      drawing.addLamp(new PagePoint(440, 62), 22);
      drawing.addGlass(new PageRect(30, 150, 447, 300));
      return drawing;
   }

   private void add(final PageRect rect, double corner, int color, double edge) {
      _boxes.add(new DrawnBox(rect, corner, color, edge));
   }

   private void addOwnLamp(final PageRect rect, double corner, int color, boolean isLit) {
      add(rect, corner, isLit ? color : DrawingColors.unlit(color), GlobalMembersDeviceDrawing.THIN);
   }

   private void addLamp(final PagePoint centre, double radius) {
      _lamp = new PageRect(centre.x() - radius, centre.y() - radius, 2 * radius, 2 * radius);
   }

   private void addGlass(final PageRect glass) {
      _glass = glass;
   }

   private void addKnobs(final PageRect first, double pitch, int count, int color) {
      for (int knob = 0; knob < count; knob++) {
         add(new PageRect(first.minX() + knob * pitch, first.minY(), first.width(), first.height()), first.width() / 2, color,
             GlobalMembersDeviceDrawing.THIN);
      }
   }

   private void addButtons(final PageRect first, double pitch) {
      for (int button = 0; button < 4; button++) {
         add(new PageRect(first.minX() + button * pitch, first.minY(), first.width(), first.height()), 1,
             button < 2 ? GlobalMembersDeviceDrawing.KEY : GlobalMembersDeviceDrawing.RED, GlobalMembersDeviceDrawing.THIN);
      }
   }

   private void addBoxOfTheSheets() {
      add(new PageRect(0, 130, 260, 470), 8, GlobalMembersDeviceDrawing.METAL, GlobalMembersDeviceDrawing.OUTLINE);
      add(new PageRect(14, 144, 220, 382), 4, GlobalMembersDeviceDrawing.CHARCOAL, 0);
      addLamp(new PagePoint(212, 560), 13);
   }

   private void addBoxOfTheBlankPaper() {
      add(new PageRect(1660, 440, 327, 614), 6, GlobalMembersDeviceDrawing.METAL, GlobalMembersDeviceDrawing.OUTLINE);
      add(new PageRect(1700, 540, 247, 430), 4, GlobalMembersDeviceDrawing.CHARCOAL, 0);
      add(new PageRect(1722, 700, 203, 250), 0, GlobalMembersDeviceDrawing.KEY, GlobalMembersDeviceDrawing.THIN);
      for (int sheet = 0; sheet < 6; sheet++) {
         add(new PageRect(1722, 735 + sheet * 34, 203, 2), 0, GlobalMembersDeviceDrawing.GREY, 0);
      }
      add(new PageRect(1712, 640, 223, 26), 3, GlobalMembersDeviceDrawing.PACK, GlobalMembersDeviceDrawing.THIN);
      add(new PageRect(1752, 660, 26, 66), 3, GlobalMembersDeviceDrawing.PACK, GlobalMembersDeviceDrawing.THIN);
      add(new PageRect(1868, 660, 26, 66), 3, GlobalMembersDeviceDrawing.PACK, GlobalMembersDeviceDrawing.THIN);
   }

   public static final double LEAST_LAMP = 6.4;

   public static DeviceDrawing of(DeviceKind kind) {
      return DeviceDrawing.of(kind, DeviceState.READY);
   }

   public static DeviceDrawing of(DeviceKind kind, DeviceState state) {
      switch (kind) {
      case AUDIO_DAC:
         return DeviceDrawing.audioDAC();
      case LOUDSPEAKER:
         return DeviceDrawing.loudspeaker();
      case HYTYPE:
         return DeviceDrawing.hyType();
      case FIRST_DIABLO:
      case SECOND_DIABLO:
         return DeviceDrawing.diablo(state);
      case TRIDENT_T80:
         return DeviceDrawing.tridentT80(state);
      case TRIDENT_T300:
         return DeviceDrawing.tridentT300(state);
      case DOVER:
         return DeviceDrawing.dover(state);
      }
      return DeviceDrawing.dover(state);
   }

   public final PageSize size() {
      return _size;
   }

   public final double heightFor(double width) {
      return width * _size.height() / _size.width();
   }

   public final List<DrawnBox> boxesIn(final PageRect frame) {
      final double        scale = frame.width() / _size.width();
      ArrayList<DrawnBox> boxes = new ArrayList<>();
      for (final DrawnBox box : _boxes) {
         final PageRect rect = box.rect();
         boxes.add(new DrawnBox(
               new PageRect(frame.minX() + rect.minX() * scale, frame.minY() + rect.minY() * scale, rect.width() * scale, rect.height() * scale),
               box.corner() * scale, box.color(), box.edge()));
      }
      return boxes;
   }

   public final PageRect lampIn(final PageRect frame) {
      final double scale = frame.width() / _size.width();
      final double side  = Math.max(DeviceDrawing.LEAST_LAMP, _lamp.width() * scale);
      return new PageRect(frame.minX() + _lamp.midX() * scale - side / 2, frame.minY() + _lamp.midY() * scale - side / 2, side, side);
   }

   public final PageRect glassIn(final PageRect frame) {
      final double scale = frame.width() / _size.width();
      return new PageRect(frame.minX() + _glass.minX() * scale, frame.minY() + _glass.minY() * scale, _glass.width() * scale,
            _glass.height() * scale);
   }

   public final PagePoint soundSourceIn(final PageRect frame) {
      final double scale = frame.width() / _size.width();
      return new PagePoint(frame.minX() + _soundSource.x() * scale, frame.minY() + _soundSource.y() * scale);
   }

   public void dispose() {
   }

}
