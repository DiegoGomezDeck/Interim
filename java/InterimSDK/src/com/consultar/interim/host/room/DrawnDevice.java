package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;

public class DrawnDevice {

   private static final double NAME_PADDING = 4;
   private static final double LARGEST_NAME = 12;

   private AltoDevice _device;
   private PageRect   _frame;
   private PageRect   _name;

   public DrawnDevice(final AltoDevice device, final PageRect frame, final PageRect name) {
      _device = device;
      _frame  = frame;
      _name   = name;
   }

   public static double nameHeightFor(double nameSize) {
      return nameSize + DrawnDevice.NAME_PADDING;
   }

   public static DrawnDevice namedInside(final AltoDevice device, final PageRect frame) {
      final DeviceLetters letters = DeviceLetters.fitting(device.name(), frame.width() / 2, DrawnDevice.LARGEST_NAME);
      final double        width   = letters.widthOf(device.name());
      return new DrawnDevice(device, frame, new PageRect(frame.midX() - width / 2, frame.midY() - letters.height() / 2, width, letters.height()));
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
