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

   private List<Integer> rows() {
      return _showsAll ? _all : _featured;
   }

   public RunSelection(RunCatalogue catalogue) {
      _catalogue = catalogue;
      _featured  = new ArrayList<>();
      _all       = new ArrayList<>();
      _showsAll  = false;
      for (int index = 0; index < catalogue.size(); index++) {
         _all.add(index);
         if (catalogue.run(index).featured()) {
            _featured.add(index);
         }
      }
      _showsAll = !canToggle();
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
      return _showsAll ? RunSelection.SHOW_FEATURED : RunSelection.SHOW_ALL + " (" + String.valueOf(_catalogue.size()) + ")";
   }

   public final void toggle() {
      if (canToggle()) {
         _showsAll = !_showsAll;
      }
   }

   public void dispose() {
   }

}
