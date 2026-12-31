package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;

public class ScreenPlacement {

   private TreeMap<Integer, TitledScreen> _screens;
   private double                         _zoom;

   public ScreenPlacement(final Map<Integer, TitledScreen> screens, double zoom) {
      _screens = new TreeMap<>(screens);
      _zoom    = zoom;
   }

   public ScreenPlacement(int machine, final TitledScreen screen, double zoom) {
      _screens = new TreeMap<>();
      _zoom    = zoom;
      _screens.putIfAbsent(machine, screen);
   }

   public final double zoom() {
      return _zoom;
   }

   public final Map<Integer, TitledScreen> screens() {
      return _screens;
   }

   public final List<Integer> machines() {
      ArrayList<Integer> machines = new ArrayList<>();
      for (final int machine : _screens.keySet()) {
         machines.add(machine);
      }
      return machines;
   }

   public final boolean shows(int machine) {
      return _screens.containsKey(machine);
   }

   public final AltoFrames framesOf(int machine) {
      return _screens.get(machine).frames();
   }

   public final PageRect frameOf(int machine) {
      return framesOf(machine).screen();
   }

   public final PageRect titleOf(int machine) {
      return _screens.get(machine).title();
   }

   public final double topOf(int machine) {
      return _screens.get(machine).top();
   }

   public final boolean hasTurnedTitle(int machine) {
      return _screens.get(machine).hasTurnedTitle();
   }

   public final Integer machineAt(final PagePoint point) {
      for (final Map.Entry<Integer, TitledScreen> machineAndScreen : _screens.entrySet()) {
         final int          machine = machineAndScreen.getKey();
         final TitledScreen screen  = machineAndScreen.getValue();
         if (screen.frames().body().contains(point)) {
            return machine;
         }
      }
      return null;
   }

   public final boolean reaches(final PageRect place) {
      for (final TitledScreen screen : _screens.values()) {
         if (screen.frames().group().meets(place) || screen.title().meets(place)) {
            return true;
         }
      }
      return false;
   }

   public final boolean isLargerThan(final ScreenPlacement other) {
      return _zoom > other._zoom + GlobalMembersScreenPlacement.SAME_ZOOM;
   }

   public final boolean hasTheScreensOf(final ScreenPlacement other) {
      for (final Map.Entry<Integer, TitledScreen> machineAndScreen : _screens.entrySet()) {
         final int          machine = machineAndScreen.getKey();
         final TitledScreen screen  = machineAndScreen.getValue();
         if (!other.shows(machine) || !other._screens.get(machine).equals(screen)) {
            return false;
         }
      }
      return _screens.size() == other._screens.size();
   }

   public void dispose() {
   }

}
