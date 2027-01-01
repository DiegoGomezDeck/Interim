package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;

public class AltoDrawing {

   private AltoFrames          _frames;
   private double              _unit;
   private ArrayList<DrawnBox> _boxes;

   private AltoDrawing(final AltoFrames frames, double unit) {
      _frames = frames;
      _unit   = unit;
      _boxes  = new ArrayList<>();
   }

   private static AltoDrawing withKeyboard(final PageSize alto) {
      final PageRect desk    = new PageRect(GlobalMembersAltoDrawing.TOP.minX(), GlobalMembersAltoDrawing.TOP.minY(), GlobalMembersAltoDrawing.WIDTH,
            GlobalMembersAltoDrawing.DESK_HEIGHT - GlobalMembersAltoDrawing.TOP.minY());
      AltoDrawing    drawing = new AltoDrawing(
            AltoDrawing.framesOf(alto, desk, GlobalMembersAltoDrawing.MONITOR, GlobalMembersAltoDrawing.DESK_HEIGHT),
            alto.width() / GlobalMembersAltoDrawing.SCREEN_WIDTH);
      drawing.addTop();
      drawing.add(GlobalMembersAltoDrawing.EDGE_OF_THE_TOP, 2, GlobalMembersAltoDrawing.CREAM, GlobalMembersAltoDrawing.OUTLINE);
      drawing.addDesk();
      return drawing;
   }

   private static AltoDrawing whole(final PageSize alto, boolean hasSecondDrive, DeviceState firstDrive) {
      AltoDrawing drawing = new AltoDrawing(
            AltoDrawing.framesOf(alto, GlobalMembersAltoDrawing.CABINET, GlobalMembersAltoDrawing.CABINET, GlobalMembersAltoDrawing.WHOLE_HEIGHT),
            alto.width() / GlobalMembersAltoDrawing.SCREEN_WIDTH);
      drawing.addTop();
      drawing.addCabinet(hasSecondDrive, firstDrive);
      drawing.addDesk();
      return drawing;
   }

   private static AltoFrames framesOf(final PageSize alto, final PageRect base, final PageRect side, double height) {
      final double   unit   = alto.width() / GlobalMembersAltoDrawing.SCREEN_WIDTH;
      final PageRect body   = new PageRect(0, 0, GlobalMembersAltoDrawing.WIDTH, height);
      final PageRect screen = new PageRect(GlobalMembersAltoDrawing.SCREEN.x() * unit, GlobalMembersAltoDrawing.SCREEN.y() * unit, alto.width(),
            alto.height());
      return new AltoFrames(AltoDrawing.scaled(body, unit), AltoDrawing.scaled(GlobalMembersAltoDrawing.MONITOR, unit),
            AltoDrawing.scaled(base, unit), AltoDrawing.scaled(side, unit), screen);
   }

   private static PageRect scaled(final PageRect rect, double scale) {
      return new PageRect(rect.minX() * scale, rect.minY() * scale, rect.width() * scale, rect.height() * scale);
   }

   private static PageRect placed(final PageRect rect, final PageRect body, double zoom) {
      final PageRect drawn = AltoDrawing.scaled(rect, zoom);
      return new PageRect(body.minX() + drawn.minX(), body.minY() + drawn.minY(), drawn.width(), drawn.height());
   }

   private static PageRect driveIn(final PageRect cabinet, final PageRect drive) {
      final double scale = cabinet.width() / GlobalMembersAltoDrawing.CABINET.width();
      return new PageRect(cabinet.minX() + (drive.minX() - GlobalMembersAltoDrawing.CABINET.minX()) * scale,
            cabinet.minY() + (drive.minY() - GlobalMembersAltoDrawing.CABINET.minY()) * scale, drive.width() * scale, drive.height() * scale);
   }

   private boolean isEmpty() {
      return _boxes.isEmpty();
   }

   private void add(final PageRect rect, double corner, int color, double edge) {
      _boxes.add(new DrawnBox(AltoDrawing.scaled(rect, _unit), corner * _unit, color, edge));
   }

   private void addWithItsShadow(final PageRect rect, double corner) {
      _boxes.add(DrawnBox.shadowOf(AltoDrawing.scaled(rect, _unit), corner * _unit, new BoxShadow(_unit)));
      add(rect, corner, GlobalMembersAltoDrawing.CREAM, GlobalMembersAltoDrawing.OUTLINE);
   }

   private void addTop() {
      add(GlobalMembersAltoDrawing.TOP, 4, DrawingColors.SHADE, GlobalMembersAltoDrawing.OUTLINE);
   }

   private void addCabinet(boolean hasSecondDrive, DeviceState firstDrive) {
      addWheel(GlobalMembersAltoDrawing.WHEEL);
      addWheel(new PageRect(GlobalMembersAltoDrawing.CABINET.maxX() - GlobalMembersAltoDrawing.WHEEL.minX() - GlobalMembersAltoDrawing.WHEEL.width(),
            GlobalMembersAltoDrawing.WHEEL.minY(), GlobalMembersAltoDrawing.WHEEL.width(), GlobalMembersAltoDrawing.WHEEL.height()));
      add(GlobalMembersAltoDrawing.PLATFORM, 3, GlobalMembersAltoDrawing.CREAM, GlobalMembersAltoDrawing.OUTLINE);
      add(GlobalMembersAltoDrawing.CASE, 4, GlobalMembersAltoDrawing.CREAM, GlobalMembersAltoDrawing.OUTLINE);
      if (hasSecondDrive) {
         addDrive(GlobalMembersAltoDrawing.SECOND_DRIVE, firstDrive == DeviceState.OFF ? DeviceState.OFF : DeviceState.READY);
         addDrive(GlobalMembersAltoDrawing.LOWER_DRIVE, firstDrive);
         addVents(GlobalMembersAltoDrawing.LOWER_DRIVE.maxY() + GlobalMembersAltoDrawing.VENT_GAP);
         return;
      }
      addDrive(GlobalMembersAltoDrawing.ONLY_DRIVE, firstDrive);
      addVents(GlobalMembersAltoDrawing.ONLY_DRIVE.maxY() + GlobalMembersAltoDrawing.VENT_GAP);
   }

   private void addWheel(final PageRect wheel) {
      add(wheel, 12, DrawingColors.RIM, GlobalMembersAltoDrawing.THIN);
   }

   private void addDrive(final PageRect front, DeviceState state) {
      for (final DrawnBox box : DeviceDrawing.of(DeviceKind.SECOND_DIABLO, state).boxesIn(front)) {
         add(box.rect(), box.corner(), box.color(), box.edge());
      }
   }

   private void addVents(double top) {
      for (double row = top; row + GlobalMembersAltoDrawing.VENT_PITCH <= GlobalMembersAltoDrawing.PLATFORM
            .minY(); row += GlobalMembersAltoDrawing.VENT_PITCH) {
         for (int slot = 0; slot < GlobalMembersAltoDrawing.SLOTS; slot++) {
            add(new PageRect(GlobalMembersAltoDrawing.CABINET.minX() + 55 + slot * GlobalMembersAltoDrawing.SLOT_PITCH, row, 50, 6), 3,
                GlobalMembersAltoDrawing.INK, 0);
         }
      }
   }

   private void addDesk() {
      addBaseOfTheMonitor();
      addWithItsShadow(GlobalMembersAltoDrawing.KEYBOARD, 7);
      addKeys();
      addMouse();
      addWithItsShadow(GlobalMembersAltoDrawing.MONITOR, 22);
      add(GlobalMembersAltoDrawing.BEZEL, 14, GlobalMembersAltoDrawing.CHARCOAL, GlobalMembersAltoDrawing.OUTLINE);
   }

   private void addBaseOfTheMonitor() {
      addWithItsShadow(GlobalMembersAltoDrawing.BASE_OF_THE_MONITOR, 6);
      add(new PageRect(GlobalMembersAltoDrawing.KEYBOARD.minX(), 378, GlobalMembersAltoDrawing.KEYBOARD.width(), 40), 3,
          GlobalMembersAltoDrawing.CHARCOAL, 0);
      add(new PageRect(185, 378, 120, 9), 0, GlobalMembersAltoDrawing.INK, 0);
   }

   private void addKeys() {
      final double top = GlobalMembersAltoDrawing.KEYBOARD.minY() + 14;
      for (int row = 0; row < 4; row++) {
         final int    keys     = 15 - row;
         final int    darkOnes = row == 0 ? 1 : 2;
         final double first    = GlobalMembersAltoDrawing.KEYBOARD.minX() + GlobalMembersAltoDrawing.KEY_PITCH * (2 + row / 2.0);
         for (int key = 0; key < keys; key++) {
            final boolean isDark = key == 0 || key >= keys - darkOnes;
            add(new PageRect(first + key * GlobalMembersAltoDrawing.KEY_PITCH, top + row * GlobalMembersAltoDrawing.KEY_PITCH,
                  GlobalMembersAltoDrawing.KEY_PITCH * 0.86, GlobalMembersAltoDrawing.KEY_PITCH * 0.82),
                1, isDark ? GlobalMembersAltoDrawing.CHARCOAL : GlobalMembersAltoDrawing.KEY, GlobalMembersAltoDrawing.THIN);
         }
      }
      add(new PageRect(GlobalMembersAltoDrawing.KEYBOARD.minX() + 5 * GlobalMembersAltoDrawing.KEY_PITCH,
            top + 4 * GlobalMembersAltoDrawing.KEY_PITCH, 9 * GlobalMembersAltoDrawing.KEY_PITCH, GlobalMembersAltoDrawing.KEY_PITCH * 0.7),
          1, GlobalMembersAltoDrawing.KEY, GlobalMembersAltoDrawing.THIN);
   }

   private void addMouse() {
      final double plug = 471;
      final double turn = GlobalMembersAltoDrawing.MOUSE.minY() - 2;
      final double tail = GlobalMembersAltoDrawing.MOUSE.midX() - GlobalMembersAltoDrawing.CABLE / 2;
      add(new PageRect(plug, 480, GlobalMembersAltoDrawing.CABLE, turn + GlobalMembersAltoDrawing.CABLE - 480), 0, GlobalMembersAltoDrawing.INK, 0);
      add(new PageRect(tail, turn, plug - tail, GlobalMembersAltoDrawing.CABLE), 0, GlobalMembersAltoDrawing.INK, 0);
      add(new PageRect(tail, turn, GlobalMembersAltoDrawing.CABLE, 8), 0, GlobalMembersAltoDrawing.INK, 0);
      addWithItsShadow(GlobalMembersAltoDrawing.MOUSE, 6);
      for (int button = 0; button < 3; button++) {
         add(new PageRect(GlobalMembersAltoDrawing.MOUSE.minX() + 5.5 + button * 13.6, GlobalMembersAltoDrawing.MOUSE.minY() + 5, 11.5, 21), 1.5,
             GlobalMembersAltoDrawing.CHARCOAL, 0);
      }
   }

   public static AltoDrawing of(AltoPortrait portrait, final PageSize alto, boolean hasSecondDrive) {
      return AltoDrawing.of(portrait, alto, hasSecondDrive, DeviceState.READY);
   }

   public static AltoDrawing of(AltoPortrait portrait, final PageSize alto, boolean hasSecondDrive, DeviceState firstDrive) {
      switch (portrait) {
      case SCREEN:
         return new AltoDrawing(AltoFrames.ofTheScreen(new PageRect(new PagePoint(0, 0), alto)), 1);
      case WITH_KEYBOARD:
         return AltoDrawing.withKeyboard(alto);
      case WHOLE:
         return AltoDrawing.whole(alto, hasSecondDrive, firstDrive);
      }
      return new AltoDrawing(AltoFrames.ofTheScreen(new PageRect(new PagePoint(0, 0), alto)), 1);
   }

   public static double unitOf(final AltoFrames alto) {
      return alto.monitor().width() / GlobalMembersAltoDrawing.MONITOR.width();
   }

   public static PageRect firstDriveIn(final PageRect cabinet, boolean hasSecondDrive) {
      return AltoDrawing.driveIn(cabinet, hasSecondDrive ? GlobalMembersAltoDrawing.LOWER_DRIVE : GlobalMembersAltoDrawing.ONLY_DRIVE);
   }

   public static PageRect secondDriveIn(final PageRect cabinet) {
      return AltoDrawing.driveIn(cabinet, GlobalMembersAltoDrawing.SECOND_DRIVE);
   }

   public static PageRect keyboardIn(final PageRect body) {
      return AltoDrawing.placed(GlobalMembersAltoDrawing.KEYBOARD, body, body.width() / GlobalMembersAltoDrawing.WIDTH);
   }

   public static PageRect mouseIn(final PageRect body) {
      return AltoDrawing.placed(GlobalMembersAltoDrawing.MOUSE, body, body.width() / GlobalMembersAltoDrawing.WIDTH);
   }

   public final PageSize size() {
      return _frames.body().size();
   }

   public final double unitIn(final PageRect body) {
      return _unit * body.width() / _frames.body().width();
   }

   public final PageRect screenIn(final PageRect body) {
      return AltoDrawing.placed(_frames.screen(), body, body.width() / _frames.body().width());
   }

   public final ScreenPlacement drawnIn(final AltoPage page, final ScreenPlacement bodies) {
      if (isEmpty()) {
         return bodies;
      }
      TreeMap<Integer, TitledScreen> screens = new TreeMap<>();
      for (final Map.Entry<Integer, TitledScreen> machineAndTitled : bodies.screens().entrySet()) {
         final int          machine = machineAndTitled.getKey();
         final TitledScreen titled  = machineAndTitled.getValue();
         final PageRect     body    = titled.frames().body();
         final double       zoom    = body.width() / _frames.body().width();
         final PageRect     screen  = AltoDrawing.placed(_frames.screen(), body, zoom);
         screens.putIfAbsent(machine,
                             titled.withFrames(new AltoFrames(body, AltoDrawing.placed(_frames.monitor(), body, zoom),
                                   AltoDrawing.placed(_frames.base(), body, zoom), AltoDrawing.placed(_frames.side(), body, zoom),
                                   page.placed(screen.minX(), screen.minY(), zoom)).withGroup(titled.frames().group())));
      }
      return new ScreenPlacement(screens, bodies.zoom());
   }

   public final List<DrawnBox> boxesIn(final PageRect body) {
      final double        zoom  = body.width() / _frames.body().width();
      ArrayList<DrawnBox> boxes = new ArrayList<>();
      for (final DrawnBox box : _boxes) {
         boxes.add(box.placedIn(AltoDrawing.placed(box.rect(), body, zoom), zoom));
      }
      return boxes;
   }

   public void dispose() {
   }

}
