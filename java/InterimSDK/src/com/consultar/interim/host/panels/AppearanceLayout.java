package com.consultar.interim.host.panels;

public class AppearanceLayout {

   private static final double LEFT                   = 14;
   private static final double RIGHT                  = 8;
   private static final double TITLE_BARS_HEIGHT      = 48;
   private static final double WIRING_HEIGHT          = 52;
   private static final double HARDWARE_SOUND_HEIGHT  = 52;
   private static final double FANS_AND_MOTORS_HEIGHT = 52;
   private static final double ROOM_BUTTON_HEIGHT     = 52;
   private static final double LINE                   = 1;
   private static final double PADDING                = 4;
   private static final double NAME_WIDTH             = 88;
   private static final double NAME_HEIGHT            = 33;
   private static final double NAME_GAP               = 8;
   private static final double SWATCHES_HEIGHT        = 44;
   private static final double LEAST_SWATCHES         = 270;
   private static final int    LOOKS                  = 3;

   private final double  _width;
   private final boolean _offersWiring;

   private PageRect rowUnder(final PageRect row, double height) {
      return new PageRect(AppearanceLayout.LEFT, row.maxY(), _width - 2 * AppearanceLayout.LEFT, height);
   }

   private double besideTheName() {
      return AppearanceLayout.LEFT + AppearanceLayout.NAME_WIDTH + AppearanceLayout.NAME_GAP;
   }

   private boolean fitsBesideTheName() {
      return _width - AppearanceLayout.RIGHT - besideTheName() >= AppearanceLayout.LEAST_SWATCHES;
   }

   private PageRect swatchesFrame() {
      final double left = fitsBesideTheName() ? besideTheName() : AppearanceLayout.LEFT;
      final double top  = AppearanceLayout.LINE + AppearanceLayout.PADDING + (fitsBesideTheName() ? 0 : AppearanceLayout.NAME_HEIGHT);
      return new PageRect(left, top, _width - AppearanceLayout.RIGHT - left, AppearanceLayout.SWATCHES_HEIGHT);
   }

   public AppearanceLayout(double width) {
      this(width, false);
   }

   public AppearanceLayout(double width, boolean offersWiring) {
      _width        = width;
      _offersWiring = offersWiring;
   }

   public final PageRect titleBarsFrame() {
      return new PageRect(AppearanceLayout.LEFT, 0, _width - 2 * AppearanceLayout.LEFT, AppearanceLayout.TITLE_BARS_HEIGHT);
   }

   public final PageRect wiringFrame() {
      return rowUnder(titleBarsFrame(), _offersWiring ? AppearanceLayout.WIRING_HEIGHT : 0);
   }

   public final PageRect hardwareSoundFrame() {
      return rowUnder(wiringFrame(), AppearanceLayout.HARDWARE_SOUND_HEIGHT);
   }

   public final PageRect fansAndMotorsFrame() {
      return rowUnder(hardwareSoundFrame(), AppearanceLayout.FANS_AND_MOTORS_HEIGHT);
   }

   public final PageRect roomButtonFrame() {
      return rowUnder(fansAndMotorsFrame(), AppearanceLayout.ROOM_BUTTON_HEIGHT);
   }

   public final PageRect lookFrame(int look) {
      final double height = swatchesFrame().maxY() + AppearanceLayout.PADDING;
      return new PageRect(0, roomButtonFrame().maxY() + look * height, _width, height);
   }

   public final PageRect lookNameFrame() {
      final double top = AppearanceLayout.LINE + AppearanceLayout.PADDING;
      return fitsBesideTheName()
            ? new PageRect(AppearanceLayout.LEFT, top + (AppearanceLayout.SWATCHES_HEIGHT - AppearanceLayout.NAME_HEIGHT) / 2,
                  AppearanceLayout.NAME_WIDTH, AppearanceLayout.NAME_HEIGHT)
            : new PageRect(AppearanceLayout.LEFT, top, _width - AppearanceLayout.LEFT - AppearanceLayout.RIGHT, AppearanceLayout.NAME_HEIGHT);
   }

   public final PageRect swatchFrame(int swatch, int swatches) {
      final PageRect all   = swatchesFrame();
      final double   width = all.width() / swatches;
      return new PageRect(all.minX() + swatch * width, all.minY(), width, all.height());
   }

   public final double height() {
      return lookFrame(AppearanceLayout.LOOKS - 1).maxY();
   }

   public void dispose() {
   }

}
