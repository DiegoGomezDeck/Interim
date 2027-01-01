package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public class DrawnDevice {

   private static final double NAME_PADDING = 4;
   private static final double LARGEST_NAME = 12;
   private static final double HALF_MARGIN  = 4;

   private AltoDevice _device;
   private PageRect   _frame;
   private PageRect   _name;
   private PackLabel  _pack;

   public DrawnDevice(final AltoDevice device, final PageRect frame, final PageRect name) {
      this(device, frame, name, PackLabel.none());
   }

   public DrawnDevice(final AltoDevice device, final PageRect frame, final PageRect name, final PackLabel pack) {
      _device = device;
      _frame  = frame;
      _name   = name;
      _pack   = pack;
   }

   public static double nameHeightFor(double nameSize) {
      return nameSize + DrawnDevice.NAME_PADDING;
   }

   public static DrawnDevice namedInside(final AltoDevice device, final PageRect frame) {
      final PageRect      glass   = DeviceDrawing.of(device.kind()).glassIn(frame);
      final PackLabel     pack    = PackLabel
            .on(new PageRect(glass.minX(), glass.minY(), glass.width() / 2 - DrawnDevice.HALF_MARGIN, glass.height()), device.pack());
      final DeviceLetters letters = DeviceLetters.fitting(device.name(), glass.width() / 2 - DrawnDevice.HALF_MARGIN, DrawnDevice.LARGEST_NAME);
      final double        width   = letters.widthOf(device.name());
      final double        middle  = pack.isShown() ? glass.midX() + glass.width() / 4 : frame.midX();
      return new DrawnDevice(device, frame, new PageRect(middle - width / 2, frame.midY() - letters.height() / 2, width, letters.height()), pack);
   }

   public final AltoDevice device() {
      return _device;
   }

   public final PageRect frame() {
      return _frame;
   }

   public final PageRect name() {
      return _name;
   }

   public final PackLabel pack() {
      return _pack;
   }

   public final PageRect withItsName() {
      final double left = Math.min(_frame.minX(), _name.minX());
      final double top  = Math.min(_frame.minY(), _name.minY());
      return new PageRect(left, top, Math.max(_frame.maxX(), _name.maxX()) - left, Math.max(_frame.maxY(), _name.maxY()) - top);
   }

   public final double nameSize() {
      return _name.height() - DrawnDevice.NAME_PADDING;
   }

   public void dispose() {
   }

}
