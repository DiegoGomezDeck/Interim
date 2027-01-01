package com.consultar.interim.host.panels;

import com.consultar.interim.shared.SetupSetting;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class AppearanceLayout {

   private static final double LEFT                         = 14;
   private static final double RIGHT                        = 8;
   private static final double TITLE_BARS_HEIGHT            = 48;
   private static final double WIRING_HEIGHT                = 52;
   private static final double HARDWARE_SOUND_HEIGHT        = 52;
   private static final double FANS_AND_MOTORS_HEIGHT       = 52;
   private static final double ROOM_BUTTON_HEIGHT           = 52;
   private static final double BACKGROUND_AND_BORDER_HEIGHT = 44;
   private static final double LINE                         = 1;
   private static final double PADDING                      = 4;
   private static final double NAME_WIDTH                   = 88;
   private static final double NAME_HEIGHT                  = 33;
   private static final double NAME_GAP                     = 8;
   private static final double SWATCHES_HEIGHT              = 44;
   private static final double LEAST_SWATCHES               = 270;
   private static final double MARK_HEIGHT                  = 18;
   private static final double UNDER_THE_MARK               = 6;

   private final double            _width;
   private final boolean           _offersWiring;
   private final boolean           _showsBackgroundAndBorder;
   private final ArrayList<String> _marked;

   private boolean isMarked(final String setting) {
      for (final String marked : _marked) {
         if (Objects.equals(marked, setting)) {
            return true;
         }
      }
      return false;
   }

   private double bottomOf(final String setting) {
      return rowOf(setting).maxY() + (isMarked(setting) ? AppearanceLayout.MARK_HEIGHT : 0);
   }

   private PageRect rowUnder(final String setting, double height) {
      return new PageRect(AppearanceLayout.LEFT, bottomOf(setting), _width - 2 * AppearanceLayout.LEFT, height);
   }

   private PageRect fullRowUnder(double top, double height) {
      return new PageRect(0, top, _width, height);
   }

   private double lookHeight() {
      return swatchesFrame().maxY() + AppearanceLayout.PADDING;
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
      this(width, false, false);
   }

   public AppearanceLayout(double width, boolean offersWiring, boolean showsBackgroundAndBorder) {
      this(width, offersWiring, showsBackgroundAndBorder, new ArrayList<>());
   }

   public AppearanceLayout(double width, boolean offersWiring, boolean showsBackgroundAndBorder, final List<String> marked) {
      _width                    = width;
      _offersWiring             = offersWiring;
      _showsBackgroundAndBorder = showsBackgroundAndBorder;
      _marked                   = new ArrayList<>(marked);
   }

   public final PageRect rowOf(final String setting) {
      if (Objects.equals(setting, SetupSetting.TITLE_BARS)) {
         return titleBarsFrame();
      }
      if (Objects.equals(setting, SetupSetting.CABLE_AND_DEVICES)) {
         return wiringFrame();
      }
      if (Objects.equals(setting, SetupSetting.HARDWARE_SOUND)) {
         return hardwareSoundFrame();
      }
      if (Objects.equals(setting, SetupSetting.FANS_AND_MOTORS)) {
         return fansAndMotorsFrame();
      }
      if (Objects.equals(setting, SetupSetting.ROOM_BUTTON)) {
         return roomButtonFrame();
      }
      if (Objects.equals(setting, SetupSetting.ALTOS)) {
         return altosFrame();
      }
      return Objects.equals(setting, SetupSetting.BACKGROUND) ? backgroundFrame() : borderFrame();
   }

   public final PageRect markFrame(final String setting) {
      return new PageRect(AppearanceLayout.LEFT, bottomOf(setting) - AppearanceLayout.UNDER_THE_MARK - AppearanceLayout.MARK_HEIGHT,
            _width - 2 * AppearanceLayout.LEFT, AppearanceLayout.MARK_HEIGHT);
   }

   public final PageRect groundFrame(final String setting) {
      final double top = rowOf(setting).minY();
      return new PageRect(0, top, _width, bottomOf(setting) - top);
   }

   public final PageRect titleBarsFrame() {
      return new PageRect(AppearanceLayout.LEFT, 0, _width - 2 * AppearanceLayout.LEFT, AppearanceLayout.TITLE_BARS_HEIGHT);
   }

   public final PageRect wiringFrame() {
      return rowUnder(SetupSetting.TITLE_BARS, _offersWiring ? AppearanceLayout.WIRING_HEIGHT : 0);
   }

   public final PageRect hardwareSoundFrame() {
      return rowUnder(SetupSetting.CABLE_AND_DEVICES, AppearanceLayout.HARDWARE_SOUND_HEIGHT);
   }

   public final PageRect fansAndMotorsFrame() {
      return rowUnder(SetupSetting.HARDWARE_SOUND, AppearanceLayout.FANS_AND_MOTORS_HEIGHT);
   }

   public final PageRect roomButtonFrame() {
      return rowUnder(SetupSetting.FANS_AND_MOTORS, AppearanceLayout.ROOM_BUTTON_HEIGHT);
   }

   public final PageRect altosFrame() {
      return fullRowUnder(bottomOf(SetupSetting.ROOM_BUTTON), lookHeight());
   }

   public final PageRect backgroundAndBorderFrame() {
      return rowUnder(SetupSetting.ALTOS, AppearanceLayout.BACKGROUND_AND_BORDER_HEIGHT);
   }

   public final PageRect backgroundFrame() {
      return fullRowUnder(backgroundAndBorderFrame().maxY(), lookHeight());
   }

   public final PageRect borderFrame() {
      return fullRowUnder(bottomOf(SetupSetting.BACKGROUND), lookHeight());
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
      return _showsBackgroundAndBorder ? bottomOf(SetupSetting.BORDER) : backgroundAndBorderFrame().maxY();
   }

   public void dispose() {
   }

}
