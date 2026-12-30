package com.consultar.interim.host.panels;

public class ActivityLayout {

   private static final double SIDE          = 14;
   private static final double TOP           = 12;
   private static final double BOTTOM        = 6;
   private static final double GROUP_HEIGHT  = 22;
   private static final double GROUP_NAME    = 100;
   private static final double BAR_HEIGHT    = 9;
   private static final double PERCENT_WIDTH = 34;
   private static final double GAP           = 10;
   private static final double GROUPS_GAP    = 6;
   private static final double ROW_HEIGHT    = 30;
   private static final double DRIVE_NAME    = 64;
   private static final double LAMP_WIDTH    = 44;
   private static final double LAMP_HEIGHT   = 22;
   private static final double LAMP_GAP      = 6;
   private static final double FOLD_HEIGHT   = 40;
   private static final double DETAIL_HEIGHT = 18;
   private static final double DETAIL_GAP    = 6;
   private static final double COLUMN_GAP    = 24;
   private static final double DETAILS_TOP   = 4;
   private static final double NOTE_GAP      = 10;
   private static final double NOTE_HEIGHT   = 32;
   private static final double NOTHING       = 46;

   private final double  _width;
   private final int     _groups;
   private final int     _drives;
   private final int     _details;
   private final boolean _detailsOpen;

   private double innerWidth() {
      return _width - 2 * ActivityLayout.SIDE;
   }

   private double groupTop(int group) {
      return ActivityLayout.TOP + group * ActivityLayout.GROUP_HEIGHT;
   }

   private double rowTop(int row) {
      return groupTop(_groups) + ActivityLayout.GROUPS_GAP + row * ActivityLayout.ROW_HEIGHT;
   }

   private double detailsTop() {
      return detailsButtonFrame().maxY() + ActivityLayout.DETAILS_TOP;
   }

   public static double heightWithNothing() {
      return ActivityLayout.NOTHING;
   }

   public ActivityLayout(double width, int groups, int drives, int details, boolean detailsOpen) {
      _width       = width;
      _groups      = groups;
      _drives      = drives;
      _details     = details;
      _detailsOpen = detailsOpen;
   }

   public final PageRect groupNameFrame(int group) {
      return new PageRect(ActivityLayout.SIDE, groupTop(group), ActivityLayout.GROUP_NAME, ActivityLayout.GROUP_HEIGHT);
   }

   public final PageRect barFrame(int group) {
      final double left = groupNameFrame(group).maxX() + ActivityLayout.GAP;
      return new PageRect(left, groupTop(group) + (ActivityLayout.GROUP_HEIGHT - ActivityLayout.BAR_HEIGHT) / 2,
            percentFrame(group).minX() - ActivityLayout.GAP - left, ActivityLayout.BAR_HEIGHT);
   }

   public final PageRect filledBarFrame(int group, int percent) {
      final PageRect bar = barFrame(group);
      return new PageRect(bar.minX(), bar.minY(), bar.width() * percent / 100, bar.height());
   }

   public final PageRect percentFrame(int group) {
      return new PageRect(_width - ActivityLayout.SIDE - ActivityLayout.PERCENT_WIDTH, groupTop(group), ActivityLayout.PERCENT_WIDTH,
            ActivityLayout.GROUP_HEIGHT);
   }

   public final PageRect driveNameFrame(int drive) {
      return new PageRect(ActivityLayout.SIDE, rowTop(drive), ActivityLayout.DRIVE_NAME, ActivityLayout.ROW_HEIGHT);
   }

   public final PageRect lampFrame(int drive, int lamp) {
      return new PageRect(driveNameFrame(drive).maxX() + lamp * (ActivityLayout.LAMP_WIDTH + ActivityLayout.LAMP_GAP),
            rowTop(drive) + (ActivityLayout.ROW_HEIGHT - ActivityLayout.LAMP_HEIGHT) / 2, ActivityLayout.LAMP_WIDTH, ActivityLayout.LAMP_HEIGHT);
   }

   public final PageRect placeFrame(int drive, int lamps) {
      final double left = lampFrame(drive, lamps).minX() + ActivityLayout.LAMP_GAP;
      return new PageRect(left, rowTop(drive), _width - ActivityLayout.SIDE - left, ActivityLayout.ROW_HEIGHT);
   }

   public final PageRect etherNameFrame() {
      return driveNameFrame(_drives);
   }

   public final PageRect etherFrame() {
      final double left = etherNameFrame().maxX();
      return new PageRect(left, rowTop(_drives), _width - ActivityLayout.SIDE - left, ActivityLayout.ROW_HEIGHT);
   }

   public final PageRect detailsButtonFrame() {
      return new PageRect(ActivityLayout.SIDE, rowTop(_drives + 1), innerWidth(), ActivityLayout.FOLD_HEIGHT);
   }

   public final PageRect detailFrame(int detail) {
      final double width = (innerWidth() - ActivityLayout.COLUMN_GAP) / 2;
      return new PageRect(ActivityLayout.SIDE + (detail % 2) * (width + ActivityLayout.COLUMN_GAP),
            detailsTop() + (detail / 2) * (ActivityLayout.DETAIL_HEIGHT + ActivityLayout.DETAIL_GAP), width, ActivityLayout.DETAIL_HEIGHT);
   }

   public final PageRect noteFrame() {
      return new PageRect(ActivityLayout.SIDE, detailFrame(_details - 1).maxY() + ActivityLayout.NOTE_GAP, innerWidth(), ActivityLayout.NOTE_HEIGHT);
   }

   public final double height() {
      return (_detailsOpen ? noteFrame().maxY() : detailsButtonFrame().maxY()) + ActivityLayout.BOTTOM;
   }

   public void dispose() {
   }

}
