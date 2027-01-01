package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import java.util.ArrayList;
import java.util.List;

public class TridentPlace {

   private static final double MONITOR_WIDTH = 310;
   private static final double CABINET_WIDTH = 490;
   private static final double SHOWN         = 74;
   private static final double WIDTH         = 140;
   private static final double GAP           = 8;
   private static final double WIRE_ABOVE    = 110;
   private static final double WIRE          = 2;
   private static final double HALO          = 1;
   private static final double NAME_ABOVE    = 60;
   private static final double WIDEST_NAME   = 190;
   private static final double NAME_SIZE     = 10;

   private AltoFrames _alto;
   private double     _right;
   private double     _unit;

   public TridentPlace(final AltoFrames alto) {
      _alto  = alto;
      _right = alto.group().maxX();
      _unit  = alto.monitor().width() / TridentPlace.MONITOR_WIDTH;
   }

   public static PageSize sizeWithPartOf(final PageSize alto) {
      return new PageSize(alto.width() * (TridentPlace.CABINET_WIDTH + TridentPlace.SHOWN) / TridentPlace.CABINET_WIDTH, alto.height());
   }

   public static AltoGroup beside(final PageSize alto) {
      return AltoGroup.thatSpreads(TridentPlace.sizeWithPartOf(alto),
                                   alto.width() * (TridentPlace.WIDTH - TridentPlace.SHOWN) / TridentPlace.CABINET_WIDTH, TridentPlace.GAP);
   }

   public final PageRect frame() {
      final double width  = TridentPlace.WIDTH * _unit;
      final double height = DeviceDrawing.of(DeviceKind.TRIDENT_T300).heightFor(width);
      return new PageRect(_right - width, _alto.body().maxY() - height, width, height);
   }

   public final DrawnDevice drawn(final AltoDevice trident) {
      final PageRect      place     = frame();
      final double        left      = Math.max(place.minX(), _alto.base().maxX());
      final PageRect      shown     = new PageRect(left, place.minY(), place.maxX() - left, place.height());
      final PageRect      glass     = DeviceDrawing.of(DeviceKind.TRIDENT_T300).glassIn(place);
      final double        glassLeft = Math.max(glass.minX(), left);
      final PageRect      inSight   = new PageRect(glassLeft, glass.minY(), glass.maxX() - glassLeft, glass.height());
      final DeviceLetters letters   = DeviceLetters.fitting(trident.name(), TridentPlace.WIDEST_NAME * _unit, TridentPlace.NAME_SIZE);
      final double        nameWidth = letters.widthOf(trident.name());
      final double        nameLeft  = Math.min(shown.midX() - nameWidth / 2, _right - nameWidth);
      return new DrawnDevice(trident, shown,
            new PageRect(nameLeft, place.maxY() - TridentPlace.NAME_ABOVE * _unit - letters.height() / 2, nameWidth, letters.height()),
            PackLabel.on(inSight, trident.pack()));
   }

   public final List<DrawnBox> boxes(DeviceState state) {
      final PageRect      place = frame();
      final double        from  = _alto.base().maxX();
      ArrayList<DrawnBox> boxes = new ArrayList<>();
      if (place.minX() > from) {
         final PageRect wire = new PageRect(from, place.maxY() - TridentPlace.WIRE_ABOVE * _unit, place.minX() - from, TridentPlace.WIRE);
         boxes.add(new DrawnBox(new PageRect(wire.minX(), wire.minY() - TridentPlace.HALO, wire.width(), TridentPlace.WIRE + 2 * TridentPlace.HALO),
               0, DrawingColors.WHITE, 0));
         boxes.add(new DrawnBox(wire, 0, DrawingColors.INK, 0));
      }
      for (final DrawnBox box : DeviceDrawing.of(DeviceKind.TRIDENT_T300, state).boxesIn(place)) {
         boxes.add(box);
      }
      return boxes;
   }

   public void dispose() {
   }

}
