package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.List;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;

public class RoomPainter_JavaDesktop {

   private static final String CABLE            = "Ethernet";
   private static final double DEVICE_NAME_SIZE = 12;

   private final List<String>                  _altoNames;
   private final BoxPainter_JavaDesktop        _boxes    = new BoxPainter_JavaDesktop();
   private final DeviceIconPainter_JavaDesktop _icons    = new DeviceIconPainter_JavaDesktop();
   private final StickerPainter_JavaDesktop    _stickers = new StickerPainter_JavaDesktop();

   public RoomPainter_JavaDesktop(final List<String> altoNames) {
      _altoNames = altoNames;
   }

   private void paintSchematic(final Graphics2D graphics, final RoomSchematic schematic) {
      _boxes.paint(graphics, schematic.boxes());
      for (final PageRect name : schematic.cableName()) {
         new NamePlate_JavaDesktop(CABLE).paintFrom(graphics, new PagePoint(name.minX(), name.midY()));
      }
      for (final PlacedDevice placed : schematic.devices()) {
         paintIcon(graphics, placed);
      }
   }

   private void paintIcon(final Graphics2D graphics, final PlacedDevice placed) {
      _icons.paint(graphics, placed.device().kind(), placed.icon());
      if (placed.hasName()) {
         new NamePlate_JavaDesktop(placed.device().name()).paintOnAPlate(graphics, DEVICE_NAME_SIZE, placed.name());
      }
   }

   public void paint(final Graphics graphics, final RoomStage stage) {
      final Graphics2D smooth = SmoothGraphics_JavaDesktop.over(graphics);
      paintSchematic(smooth, stage.schematic());
      _boxes.paint(smooth, stage.drawing());
      for (final DrawnDevice device : stage.drawnDevices()) {
         new NamePlate_JavaDesktop(device.device().name()).paintOnAPlate(smooth, device.nameSize(), device.name());
      }
      smooth.dispose();
   }

   public void paintStickers(final Graphics graphics, final RoomStage stage) {
      if (!stage.hasNamesOnTheMonitors()) {
         return;
      }
      final Graphics2D      smooth    = SmoothGraphics_JavaDesktop.over(graphics);
      final ScreenPlacement placement = stage.placement();
      for (final int machine : placement.screens().keySet()) {
         final NameSticker sticker = new NameSticker(placement.framesOf(machine).monitor());
         _stickers.paint(smooth, _altoNames.get(machine), sticker.textSize(), sticker.label());
      }
      smooth.dispose();
   }

}
