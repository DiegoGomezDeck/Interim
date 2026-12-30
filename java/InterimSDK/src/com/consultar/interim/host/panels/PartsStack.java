package com.consultar.interim.host.panels;

import java.util.ArrayList;
import java.util.List;

public class PartsStack {

   private final double               _width;
   private final ArrayList<PanelPart> _parts;

   private double topOf(int part) {
      return part == 0 ? 0 : frame(part - 1).maxY() + PartsStack.GAP;
   }

   public static final double GAP = 8;

   public PartsStack(double width, final List<PanelPart> parts) {
      _width = width;
      _parts = new ArrayList<>(parts);
   }

   public final PageRect frame(int part) {
      return new PageRect(0, topOf(part), _width, _parts.get(part).height());
   }

   public final double height() {
      return _parts.isEmpty() ? 0 : frame(_parts.size() - 1).maxY();
   }

   public void dispose() {
   }

}
