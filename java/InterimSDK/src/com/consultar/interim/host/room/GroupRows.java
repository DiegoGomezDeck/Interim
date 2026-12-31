package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class GroupRows {

   private static final double ROUNDS = 1e-6;

   private ArrayList<List<AltoGroup>> _rows;

   private GroupRows(final List<List<AltoGroup>> rows) {
      _rows = new ArrayList<>(rows);
   }

   private static GroupRows evenly(final List<AltoGroup> groups, int rows) {
      final int                  machines = SharedConversions.toInt(groups.size());
      ArrayList<List<AltoGroup>> split    = new ArrayList<>();
      int                        next     = 0;
      for (int row = 0; row < rows; row++) {
         final int            inTheRow = machines / rows + (row < machines % rows ? 1 : 0);
         ArrayList<AltoGroup> placed   = new ArrayList<>();
         for (int column = 0; column < inTheRow; column++) {
            placed.add(groups.get(next++));
         }
         split.add(new ArrayList<>(placed));
      }
      return new GroupRows(split);
   }

   private static void addSplits(final List<AltoGroup> groups, int from, int rows, final List<List<AltoGroup>> above, List<GroupRows> splits) {
      ArrayList<AltoGroup> row = new ArrayList<>();
      for (int next = from; next < groups.size(); next++) {
         row.add(groups.get(next));
         final int                  left  = SharedConversions.toInt(groups.size() - next) - 1;
         ArrayList<List<AltoGroup>> split = new ArrayList<>(above);
         split.add(new ArrayList<>(row));
         if (rows == 1 && left == 0) {
            splits.add(new GroupRows(split));
         }
         if (rows > 1 && left >= rows - 1) {
            GroupRows.addSplits(groups, next + 1, rows - 1, split, splits);
         }
      }
   }

   private static double widthOf(final List<AltoGroup> row) {
      double width = 0;
      for (final AltoGroup group : row) {
         width += group.size().width();
      }
      return width;
   }

   private static AltoGroup tallestOf(final List<AltoGroup> row) {
      int tallest = 0;
      for (int index = 1; index < row.size(); index++) {
         if (row.get(index).size().height() > row.get(tallest).size().height()) {
            tallest = index;
         }
      }
      return row.get(tallest);
   }

   private List<List<AltoGroup>> rowsAsLongAs(final List<AltoGroup> row) {
      ArrayList<List<AltoGroup>> rows = new ArrayList<>();
      for (final List<AltoGroup> other : _rows) {
         if (other.size() == row.size()) {
            rows.add(new ArrayList<>(other));
         }
      }
      return rows;
   }

   private static List<GroupColumn> narrowestColumnsOf(final List<List<AltoGroup>> rows, double zoom) {
      ArrayList<GroupColumn> columns = new ArrayList<>();
      for (int column = 0; column < rows.get(0).size(); column++) {
         ArrayList<AltoGroup> groups = new ArrayList<>();
         for (final List<AltoGroup> row : rows) {
            groups.add(row.get(column));
         }
         columns.add(new GroupColumn(groups, zoom));
      }
      return columns;
   }

   private static double spareOf(final List<GroupColumn> columns, double free) {
      double spare = free;
      for (final GroupColumn column : columns) {
         spare -= column.width();
      }
      return spare;
   }

   private static List<GroupColumn> columnsOf(final List<List<AltoGroup>> rows, double free, double zoom) {
      List<GroupColumn> columns = GroupRows.narrowestColumnsOf(rows, zoom);
      double            spare   = Math.max(0.0, GroupRows.spareOf(columns, free));
      for (GroupColumn column : columns) {
         spare = column.widen(spare);
      }
      return columns;
   }

   private List<GroupColumn> columnsFor(final List<AltoGroup> row, double free, double zoom) {
      final List<List<AltoGroup>> aligned = rowsAsLongAs(row);
      if (GroupRows.spareOf(GroupRows.narrowestColumnsOf(aligned, zoom), free) < -GroupRows.ROUNDS) {
         return GroupRows.columnsOf(new ArrayList<>(Arrays.asList(new ArrayList<>(row))), free, zoom);
      }
      return GroupRows.columnsOf(aligned, free, zoom);
   }

   public static List<GroupRows> of(final List<AltoGroup> groups) {
      ArrayList<GroupRows> arrangements = new ArrayList<>();
      for (int rows = 1; rows <= SharedConversions.toInt(groups.size()); rows++) {
         arrangements.add(GroupRows.evenly(groups, rows));
         GroupRows.addSplits(groups, 0, rows, new ArrayList<>(), arrangements);
      }
      return arrangements;
   }

   public static List<GroupRows> evenOf(final List<AltoGroup> groups) {
      ArrayList<GroupRows> arrangements = new ArrayList<>();
      for (int rows = 1; rows <= SharedConversions.toInt(groups.size()); rows++) {
         arrangements.add(GroupRows.evenly(groups, rows));
      }
      return arrangements;
   }

   public final int rows() {
      return SharedConversions.toInt(_rows.size());
   }

   public final int longest() {
      int longest = 0;
      for (final List<AltoGroup> row : _rows) {
         longest = Math.max(longest, SharedConversions.toInt(row.size()));
      }
      return longest;
   }

   public final double widthAt(double zoom, final TitlePlace titles, final RowLanes lanes) {
      double width = 0;
      for (final List<AltoGroup> row : _rows) {
         width = Math.max(width, GroupRows.widthOf(row) * zoom + SharedConversions.toInt(row.size()) * (titles.spaceBeside() + lanes.beside()));
      }
      return width;
   }

   public final double heightAt(double zoom, final TitlePlace titles, final RowLanes lanes) {
      double height = 0;
      for (final List<AltoGroup> row : _rows) {
         height += lanes.above() + titles.spaceAbove() + GroupRows.tallestOf(row).heightAt(zoom) + lanes.below();
      }
      return height;
   }

   public final double zoomIn(final AltoPage area, final TitlePlace titles, final RowLanes lanes) {
      double height = 0;
      double free   = area.rect().height() - (rows() + 1) * titles.gapAbove() - rows() * lanes.height();
      for (final List<AltoGroup> row : _rows) {
         height += GroupRows.tallestOf(row).size().height();
         free   -= GroupRows.tallestOf(row).foot();
      }
      double zoom = free / height;
      for (final List<AltoGroup> row : _rows) {
         final int groups = SharedConversions.toInt(row.size());
         zoom = Math.min(zoom, (area.rect().width() - (groups + 1) * titles.gapBeside() - groups * lanes.beside()) / GroupRows.widthOf(row));
      }
      return zoom;
   }

   public final List<PageRect> spreadIn(final AltoPage area, double zoom, final TitlePlace titles, final RowLanes lanes) {
      final double        above     = lanes.above() + titles.spaceAbove();
      final double        gapOfRows = (area.rect().height() - heightAt(zoom, titles, lanes)) / (rows() + 1);
      ArrayList<PageRect> places    = new ArrayList<>();
      double              top       = area.rect().minY() + gapOfRows;
      for (final List<AltoGroup> row : _rows) {
         final int               groups  = SharedConversions.toInt(row.size());
         final List<GroupColumn> columns = columnsFor(row, area.rect().width() - (groups + 1) * titles.gapBeside() - groups * lanes.beside(), zoom);
         double                  taken   = groups * (titles.spaceBeside() + lanes.beside());
         for (final GroupColumn column : columns) {
            taken += column.width();
         }
         final double gap  = (area.rect().width() - taken) / (groups + 1);
         double       left = area.rect().minX() + gap;
         for (int index = 0; index < row.size(); index++) {
            places.add(columns.get(index).placeOf(row.get(index), left + titles.spaceBeside(), top + above));
            left += titles.spaceBeside() + columns.get(index).width() + lanes.beside() + gap;
         }
         top += above + GroupRows.tallestOf(row).heightAt(zoom) + lanes.below() + gapOfRows;
      }
      return places;
   }

   public void dispose() {
   }

}
