package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import java.util.ArrayList;
import java.util.List;

public class DoverPlace {

   private static final double WIDTH                     = 1987;
   private static final double HEIGHT                    = 1054;
   private static final double MONITOR_WIDTH             = 310;
   private static final double BODY_WIDTH                = 490;
   private static final double SHOWN                     = 0.29;
   private static final double GAP                       = 8;
   private static final double FOOT                      = 24;
   private static final double LARGE_NAME                = 12;
   private static final double SMALL_NAME                = 10;
   private static final double LARGE_FROM                = 0.45;
   private static final double NAME_WIDTH                = 48;
   private static final double WIRE                      = 2;
   private static final double HALO                      = 1;
   private static final double START_OF_THE_FOOT         = 390;
   private static final double MIDDLE_OF_THE_FOOT        = 980;
   private static final double MIDDLE_HEIGHT_OF_THE_FOOT = 890;

   private AltoFrames   _alto;
   private AltoPortrait _portrait;
   private double       _unit;

   private static double scaleIn(AltoPortrait portrait) {
      return portrait == AltoPortrait.WHOLE ? 0.5 : 0.4;
   }

   private double floorBehind() {
      return _alto.body().minY() + (_portrait == AltoPortrait.WHOLE ? 808 : 570) * _unit;
   }

   private double floorBeside() {
      return _portrait == AltoPortrait.WHOLE ? _alto.body().maxY() : _alto.body().maxY() - 25 * _unit;
   }

   private boolean isUnder() {
      return _alto.group().maxY() > _alto.body().maxY() + DoverPlace.FOOT;
   }

   private double partOfTheWay(double right, double width) {
      final double hidden = _alto.body().minX() - _alto.body().width() * DoverPlace.SHOWN + width;
      final double whole  = _alto.body().minX() - DoverPlace.GAP;
      return Math.max(0.0, Math.min(1.0, (hidden - right) / (hidden - whole)));
   }

   private PageRect frameBehind() {
      final double width  = DoverPlace.WIDTH * DoverPlace.scaleIn(_portrait) * _unit;
      final double height = DoverPlace.HEIGHT * DoverPlace.scaleIn(_portrait) * _unit;
      final double left   = _alto.group().minX();
      final double floor  = floorBehind() + (floorBeside() - floorBehind()) * partOfTheWay(left + width, width);
      return new PageRect(left, floor - height, width, height);
   }

   private double lastShown() {
      return isUnder() ? _alto.body().maxX() : _alto.monitor().midX();
   }

   private PageRect nameIn(final PageRect frame) {
      final double scale  = frame.width() / DoverPlace.WIDTH;
      final double height = DrawnDevice.nameHeightFor(_unit > DoverPlace.LARGE_FROM || isUnder() ? DoverPlace.LARGE_NAME : DoverPlace.SMALL_NAME);
      final double shown  = isUnder() ? frame.width() : Math.min(frame.maxX(), _alto.body().minX()) - frame.minX();
      final double middle = Math.min(shown / 2, DoverPlace.MIDDLE_OF_THE_FOOT * scale);
      final double top    = middle > DoverPlace.START_OF_THE_FOOT * scale + DoverPlace.NAME_WIDTH / 2
            ? DoverPlace.MIDDLE_HEIGHT_OF_THE_FOOT * scale - height / 2
            : 600 * scale + DoverPlace.HALO * 3;
      return new PageRect(frame.minX() + Math.max(0.0, middle - DoverPlace.NAME_WIDTH / 2), frame.minY() + top, DoverPlace.NAME_WIDTH, height);
   }

   private static void addWire(final PageRect wire, List<DrawnBox> boxes) {
      boxes.add(new DrawnBox(new PageRect(wire.minX() - DoverPlace.HALO, wire.minY() - DoverPlace.HALO, wire.width() + 2 * DoverPlace.HALO,
            wire.height() + 2 * DoverPlace.HALO), 0, DrawingColors.WHITE, 0));
      boxes.add(new DrawnBox(wire, 0, DrawingColors.INK, 0));
   }

   private void addWireTo(final PageRect frame, List<DrawnBox> boxes) {
      final double inside = 10;
      if (isUnder()) {
         final double from = _alto.body().maxY() - inside;
         DoverPlace.addWire(new PageRect(_alto.monitor().midX() - DoverPlace.WIRE / 2, from, DoverPlace.WIRE, frame.minY() + inside - from), boxes);
         return;
      }
      final double from = frame.maxX() - 160 * frame.width() / DoverPlace.WIDTH;
      final double to   = _alto.base().minX() + inside;
      if (from < _alto.base().minX()) {
         final double height = _alto.body().minY() + (_portrait == AltoPortrait.WHOLE ? 788 : 555) * _unit;
         DoverPlace.addWire(new PageRect(from, height, to - from, DoverPlace.WIRE), boxes);
      }
   }

   public DoverPlace(final AltoFrames alto, AltoPortrait portrait) {
      _alto     = alto;
      _portrait = portrait;
      _unit     = alto.monitor().width() / DoverPlace.MONITOR_WIDTH;
   }

   public static AltoGroup behind(final PageSize alto, final PageSize withDevices, AltoPortrait portrait) {
      final double dover = alto.width() * DoverPlace.WIDTH * DoverPlace.scaleIn(portrait) / DoverPlace.BODY_WIDTH;
      final double shown = alto.width() * DoverPlace.SHOWN;
      return AltoGroup.withLeft(SpreadingWidth.from(shown, dover - shown, DoverPlace.GAP), withDevices);
   }

   public static AltoGroup under(final PageSize alto, final PageSize withDevices) {
      return AltoGroup.withFoot(new PageSize(withDevices.width(), alto.height() + alto.width() * DoverPlace.HEIGHT / DoverPlace.WIDTH),
                                DoverPlace.FOOT);
   }

   public final PageRect frame() {
      if (!isUnder()) {
         return frameBehind();
      }
      final double width  = _alto.body().width();
      final double height = width * DoverPlace.HEIGHT / DoverPlace.WIDTH;
      return new PageRect(_alto.body().minX(), _alto.group().maxY() - height, width, height);
   }

   public final PageRect besideTheAlto() {
      final PageRect place = frame();
      final double   end   = isUnder() ? place.maxX() : Math.min(place.maxX(), _alto.body().minX());
      return new PageRect(place.minX(), place.minY(), end - place.minX(), place.height());
   }

   public final DrawnDevice drawn(final AltoDevice dover) {
      final PageRect place = frame();
      return new DrawnDevice(dover, new PageRect(place.minX(), place.minY(), Math.min(place.maxX(), lastShown()) - place.minX(), place.height()),
            nameIn(place));
   }

   public final List<DrawnBox> boxes(DeviceState state) {
      final PageRect      place = frame();
      final double        cut   = lastShown();
      ArrayList<DrawnBox> boxes = new ArrayList<>();
      addWireTo(place, boxes);
      for (final DrawnBox box : DeviceDrawing.of(DeviceKind.DOVER, state).boxesIn(place)) {
         final double right = Math.min(cut, box.rect().maxX());
         if (right > box.rect().minX()) {
            boxes.add(new DrawnBox(new PageRect(box.rect().minX(), box.rect().minY(), right - box.rect().minX(), box.rect().height()), box.corner(),
                  box.color(), box.edge()));
         }
      }
      return boxes;
   }

   public void dispose() {
   }

}
