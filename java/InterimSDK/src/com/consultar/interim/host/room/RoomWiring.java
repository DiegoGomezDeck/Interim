package com.consultar.interim.host.room;

import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.Run;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class RoomWiring {

   private static final double CABLE_LANE          = 34;
   private static final double DEVICES_LANE        = 70;
   private static final double DEVICES_BESIDE_LANE = 52;

   private ArrayList<Boolean>          _onTheCable;
   private ArrayList<List<AltoDevice>> _devices;
   private boolean                     _isBeside;
   private boolean                     _isDrawn;

   private RoomWiring(final List<Boolean> onTheCable, final List<List<AltoDevice>> devices, boolean isBeside, boolean isDrawn) {
      _onTheCable = new ArrayList<>(onTheCable);
      _devices    = new ArrayList<>(devices);
      _isBeside   = isBeside;
      _isDrawn    = isDrawn;
   }

   public static RoomWiring none() {
      return new RoomWiring(new ArrayList<>(), new ArrayList<>(), false, false);
   }

   public static RoomWiring of(final Room room) {
      ArrayList<Run> runs = new ArrayList<>();
      for (int machine = 0; machine < room.size(); machine++) {
         runs.add(room.machine(machine).run());
      }
      return RoomWiring.of(room, runs);
   }

   public static RoomWiring of(final Room room, final List<Run> runs) {
      ArrayList<Boolean>          onTheCable = new ArrayList<>();
      ArrayList<List<AltoDevice>> devices    = new ArrayList<>();
      for (int machine = 0; machine < room.size(); machine++) {
         onTheCable.add(room.machine(machine).isOnTheRoomCable());
         devices.add(AltoDevices.of(runs.get(SharedConversions.toIndex(machine))));
      }
      return new RoomWiring(onTheCable, devices, false, false);
   }

   public final RoomWiring withDevicesBeside() {
      return new RoomWiring(_onTheCable, _devices, true, false);
   }

   public final RoomWiring withDrawnDevices() {
      return new RoomWiring(_onTheCable, _devices, false, true);
   }

   public final boolean hasDrawnDevices() {
      return _isDrawn;
   }

   public final boolean hasDevicesBeside() {
      return _isBeside;
   }

   public final int machines() {
      return SharedConversions.toInt(_devices.size());
   }

   public final boolean isEmpty() {
      return !hasCable() && !hasDevices();
   }

   public final boolean hasCable() {
      for (int machine = 0; machine < machines(); machine++) {
         if (isOnTheCable(machine)) {
            return true;
         }
      }
      return false;
   }

   public final boolean hasDevices() {
      for (final List<AltoDevice> devices : _devices) {
         if (!devices.isEmpty()) {
            return true;
         }
      }
      return false;
   }

   public final boolean isOnTheCable(int machine) {
      return _onTheCable.get(SharedConversions.toIndex(machine));
   }

   public final List<AltoDevice> devicesOf(int machine) {
      return _devices.get(SharedConversions.toIndex(machine));
   }

   public final boolean hasFirstPack(int machine) {
      if (machine >= machines()) {
         return false;
      }
      for (final AltoDevice device : devicesOf(machine)) {
         if (device.isOfEveryAlto()) {
            return true;
         }
      }
      return false;
   }

   public final AltoDevice firstDriveOf(int machine) {
      if (machine < machines()) {
         for (final AltoDevice device : devicesOf(machine)) {
            if (device.isOfEveryAlto()) {
               return device;
            }
         }
      }
      return new AltoDevice(DeviceKind.FIRST_DIABLO, "Diablo");
   }

   public final boolean hasDover(int machine) {
      for (final AltoDevice device : devicesOf(machine)) {
         if (device.kind() == DeviceKind.DOVER) {
            return true;
         }
      }
      return false;
   }

   public final boolean countsSheetsOn(final AltoDevice device, int machine) {
      return device.kind() == DeviceKind.DOVER || (device.kind() == DeviceKind.HYTYPE && !hasDover(machine));
   }

   public final RowLanes lanes() {
      final double above = hasCable() ? RoomWiring.CABLE_LANE : 0;
      if (_isDrawn || !hasDevices()) {
         return new RowLanes(above, 0, 0);
      }
      return _isBeside ? new RowLanes(above, 0, RoomWiring.DEVICES_BESIDE_LANE) : new RowLanes(above, RoomWiring.DEVICES_LANE, 0);
   }

   public void dispose() {
   }

}
