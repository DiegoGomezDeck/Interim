package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;

public class PlacedDevice {

   private static final double LEAD        = 12;
   private static final double WIRE        = 2;
   private static final double ICON        = 36;
   private static final double NAME_HEIGHT = 16;
   private static final double NAME_GAP    = 2;
   private static final double NAME_SIZE   = 12;
   private static final double LAMP        = 12;
   private static final double WIDEST_SLOT = 112;
   private static final double LEAST_SLOT  = 92;
   private static final double SLOT_BESIDE = 48;

   private AltoDevice _device;
   private PagePoint  _plug;
   private double     _lead;
   private double     _slot;
   private boolean    _isBeside;

   public PlacedDevice(final AltoDevice device, final AltoFrames alto, int place, int devices, boolean isBeside) {
      _device   = device;
      _plug     = new PagePoint(0, 0);
      _lead     = PlacedDevice.LEAD + (isBeside ? alto.body().maxX() - alto.side().maxX() : 0);
      _slot     = isBeside ? Math.min(PlacedDevice.SLOT_BESIDE, alto.side().height() / devices)
            : Math.min(PlacedDevice.WIDEST_SLOT, alto.base().width() / devices);
      _isBeside = isBeside;
      final double fromTheMiddle = (place - (devices - 1) / 2.0) * _slot;
      _plug = _isBeside ? new PagePoint(alto.side().maxX(), alto.side().midY() + fromTheMiddle)
            : new PagePoint(alto.base().midX() + fromTheMiddle, alto.base().maxY());
   }

   public final AltoDevice device() {
      return _device;
   }

   public final boolean hasName() {
      return !_isBeside && _slot >= PlacedDevice.LEAST_SLOT;
   }

   public final PageRect wire() {
      return _isBeside ? new PageRect(_plug.x(), _plug.y() - PlacedDevice.WIRE / 2, _lead, PlacedDevice.WIRE)
            : new PageRect(_plug.x() - PlacedDevice.WIRE / 2, _plug.y(), PlacedDevice.WIRE, _lead);
   }

   public final PageRect icon() {
      return _isBeside ? new PageRect(_plug.x() + _lead, _plug.y() - PlacedDevice.ICON / 2, PlacedDevice.ICON, PlacedDevice.ICON)
            : new PageRect(_plug.x() - PlacedDevice.ICON / 2, _plug.y() + _lead, PlacedDevice.ICON, PlacedDevice.ICON);
   }

   public final PageRect name() {
      return new PageRect(_plug.x() - _slot / 2, icon().maxY() + PlacedDevice.NAME_GAP, _slot, PlacedDevice.NAME_HEIGHT);
   }

   public final PageRect lamp() {
      return new PageRect(icon().maxX() - PlacedDevice.LAMP / 2, icon().minY() - PlacedDevice.LAMP / 2, PlacedDevice.LAMP, PlacedDevice.LAMP);
   }

   public final PageRect plate() {
      final double width = new DeviceLetters(PlacedDevice.NAME_SIZE).widthOf(_device.name());
      return new PageRect(name().midX() - width / 2, name().minY(), width, name().height());
   }

   public final PageRect frame() {
      if (_isBeside) {
         return new PageRect(_plug.x(), icon().minY(), _lead + PlacedDevice.ICON, PlacedDevice.ICON);
      }
      return new PageRect(name().minX(), _plug.y(), _slot, name().maxY() - _plug.y());
   }

   public void dispose() {
   }

}
