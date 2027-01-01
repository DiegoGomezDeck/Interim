package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.FingerPlace;
import com.consultar.interim.host.panels.PageRect;
import java.util.Objects;

public class HelpPlace {

   private String   _section;
   private String   _label;
   private PageRect _button;
   private int      _printsFor;

   private HelpPlace(final String section, final String label, final PageRect button, int printsFor) {
      _section   = section;
      _label     = label;
      _button    = button;
      _printsFor = printsFor;
   }

   private static HelpPlace about(final String name, final String section, final PageRect button, int printsFor) {
      return new HelpPlace(section, "About the " + name, button, printsFor);
   }

   private static boolean isAPrinter(DeviceKind kind) {
      return kind == DeviceKind.DOVER || kind == DeviceKind.HYTYPE;
   }

   private static String sectionOf(DeviceKind kind) {
      switch (kind) {
      case AUDIO_DAC:
      case LOUDSPEAKER:
         return "sound";
      case DOVER:
      case HYTYPE:
         return "printers";
      default:
         return "disks";
      }
   }

   private static PageRect fingerWidthAround(final PageRect drawn, final PageRect body) {
      final PageRect finger = FingerPlace.around(drawn);
      final double   left   = Math.max(body.minX(), finger.minX());
      final double   top    = Math.max(body.minY(), finger.minY());
      return new PageRect(left, top, Math.min(body.maxX(), finger.maxX()) - left, Math.min(body.maxY(), finger.maxY()) - top);
   }

   public static final int NO_ALTO = -1;

   public static HelpPlace keyboardIn(final PageRect body) {
      return new HelpPlace("keyboard", "How to use the keyboard", AltoDrawing.keyboardIn(body), HelpPlace.NO_ALTO);
   }

   public static HelpPlace mouseIn(final PageRect body) {
      return new HelpPlace("mouse", "How to use the mouse", HelpPlace.fingerWidthAround(AltoDrawing.mouseIn(body), body), HelpPlace.NO_ALTO);
   }

   public static HelpPlace driveUnderTheDesk(final DrawnDevice drive, final PageRect body) {
      return HelpPlace.about(drive.device().name(), HelpPlace.sectionOf(drive.device().kind()),
                             HelpPlace.fingerWidthAround(drive.withItsName(), body), HelpPlace.NO_ALTO);
   }

   public static HelpPlace deviceAt(final AltoDevice device, int machine, final PageRect frame) {
      return HelpPlace.about(device.name(), HelpPlace.sectionOf(device.kind()), frame,
                             HelpPlace.isAPrinter(device.kind()) ? machine : HelpPlace.NO_ALTO);
   }

   public static HelpPlace ethernetAt(final PageRect name) {
      return HelpPlace.about("Ethernet", "ethernet", FingerPlace.around(name), HelpPlace.NO_ALTO);
   }

   public final String section() {
      return _section;
   }

   public final String label() {
      return _label;
   }

   public final PageRect button() {
      return _button;
   }

   public final int printsFor() {
      return _printsFor;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof HelpPlace)) {
         return false;
      }
      final HelpPlace other = (HelpPlace) object;
      return Objects.equals(_section, other._section) && Objects.equals(_label, other._label) && _button.equals(other._button)
            && _printsFor == other._printsFor;
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_section);
      hash = 31 * hash + Objects.hashCode(_label);
      hash = 31 * hash + Objects.hashCode(_button);
      hash = 31 * hash + Integer.hashCode(_printsFor);
      return hash;
   }

   public void dispose() {
   }

}
