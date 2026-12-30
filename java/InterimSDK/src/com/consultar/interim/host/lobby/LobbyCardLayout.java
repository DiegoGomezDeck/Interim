package com.consultar.interim.host.lobby;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class LobbyCardLayout {

   private static final double GAP             = 6;
   private static final double GAP_OVER_TRAITS = 8;

   private final LobbyCardShape    _shape;
   private final ArrayList<Double> _textHeights;
   private final double            _traitsHeight;

   private static double withGap(double height) {
      return height > 0 ? height + LobbyCardLayout.GAP : 0;
   }

   private double textTop(int text) {
      double top = _shape.textCorner().y();
      for (int above = 0; above < text; above++) {
         top += LobbyCardLayout.withGap(_textHeights.get(SharedConversions.toIndex(above)));
      }
      return top;
   }

   private double textsHeight() {
      return textTop(SharedConversions.toInt(_textHeights.size())) - _shape.textCorner().y();
   }

   public LobbyCardLayout(final LobbyCardShape shape, final List<Double> textHeights, double traitsHeight) {
      _shape        = shape;
      _textHeights  = new ArrayList<>(textHeights);
      _traitsHeight = traitsHeight;
   }

   public final double bodyHeight() {
      return _shape.topPadding() + textsHeight() + LobbyCardLayout.GAP_OVER_TRAITS + _traitsHeight + _shape.bottomPadding();
   }

   public final PageRect textFrame(int text) {
      return new PageRect(_shape.textCorner().x(), textTop(text), _shape.bodyWidth(), _textHeights.get(SharedConversions.toIndex(text)));
   }

   public final PageRect traitsFrame() {
      return new PageRect(_shape.textCorner().x(), _shape.height() - _shape.bottomPadding() - _traitsHeight, _shape.bodyWidth(), _traitsHeight);
   }

   public void dispose() {
   }

}
