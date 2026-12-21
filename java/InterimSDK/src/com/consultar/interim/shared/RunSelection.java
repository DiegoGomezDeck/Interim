package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;

public class RunSelection {

   private static final String SHOW_ALL      = "Show all runs";
   private static final String SHOW_FEATURED = "Show featured runs";

   private RunCatalogue       _catalogue;
   private ArrayList<Integer> _featured;
   private ArrayList<Integer> _all;
   private boolean            _showsAll;

   private RunSelection(RunCatalogue catalogue, boolean keepsTheUDPCable) {
      _catalogue = catalogue;
      _featured  = new ArrayList<>();
      _all       = new ArrayList<>();
      _showsAll  = false;
      select(keepsTheUDPCable);
   }

   private void select(boolean keepsTheUDPCable) {
      for (int index = 0; index < _catalogue.size(); index++) {
         final Run run = _catalogue.run(index);
         if (keepsTheUDPCable || !run.isOnUDPCable()) {
            _all.add(index);
            if (run.featured()) {
               _featured.add(index);
            }
         }
      }
      _showsAll = !canToggle();
   }

   private List<Integer> rows() {
      return _showsAll ? _all : _featured;
   }

   public RunSelection(RunCatalogue catalogue) {
      _catalogue = catalogue;
      _featured  = new ArrayList<>();
      _all       = new ArrayList<>();
      _showsAll  = false;
      select(true);
   }

   public static RunSelection withoutTheUDPCable(RunCatalogue catalogue) {
      return new RunSelection(catalogue, false);
   }

   public final boolean showsAll() {
      return _showsAll;
   }

   public final int size() {
      return SharedConversions.toInt(rows().size());
   }

   public final Run run(int row) {
      return _catalogue.run(catalogueIndex(row));
   }

   public final int catalogueIndex(int row) {
      return rows().get(SharedConversions.toIndex(row));
   }

   public final boolean canToggle() {
      return !_featured.isEmpty() && _featured.size() < _all.size();
   }

   public final String toggleTitle() {
      return _showsAll ? RunSelection.SHOW_FEATURED : RunSelection.SHOW_ALL + " (" + String.valueOf(_all.size()) + ")";
   }

   public final void toggle() {
      if (canToggle()) {
         _showsAll = !_showsAll;
      }
   }

   public void dispose() {
   }

}
