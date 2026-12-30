package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import java.util.ArrayList;
import java.util.List;

public class DrawnShadows {

   private static boolean isInside(final PageRect rect, final PageRect other) {
      return rect.minX() >= other.minX() && rect.minY() >= other.minY() && rect.maxX() <= other.maxX() && rect.maxY() <= other.maxY();
   }

   private static boolean isInsideAnother(final DrawnBox piece, final List<DrawnBox> pieces) {
      for (final DrawnBox other : pieces) {
         if (!other.rect().equals(piece.rect()) && DrawnShadows.isInside(piece.rect(), other.rect())) {
            return true;
         }
      }
      return false;
   }

   private static boolean isAPiece(final DrawnBox box) {
      return box.edge() >= GlobalMembersDrawnShadows.EDGE_OF_A_PIECE;
   }

   private static boolean hasItsOwnShadow(int box, final List<DrawnBox> boxes) {
      return box > 0 && boxes.get(box - 1).isAShadow() && boxes.get(box - 1).rect().equals(boxes.get(box).rect());
   }

   private static List<DrawnBox> piecesOf(final List<DrawnBox> boxes) {
      ArrayList<DrawnBox> pieces = new ArrayList<>();
      for (final DrawnBox box : boxes) {
         if (DrawnShadows.isAPiece(box)) {
            pieces.add(box);
         }
      }
      return pieces;
   }

   public static List<DrawnBox> of(final List<DrawnBox> boxes, double unit) {
      final List<DrawnBox> pieces  = DrawnShadows.piecesOf(boxes);
      ArrayList<DrawnBox>  shadows = new ArrayList<>();
      for (int box = 0; box < boxes.size(); box++) {
         if (DrawnShadows.isAPiece(boxes.get(box)) && !DrawnShadows.hasItsOwnShadow(box, boxes)
               && !DrawnShadows.isInsideAnother(boxes.get(box), pieces)) {
            shadows.add(DrawnBox.shadowOf(boxes.get(box).rect(), boxes.get(box).corner(), new BoxShadow(unit)));
         }
      }
      return shadows;
   }

   public void dispose() {
   }

}
