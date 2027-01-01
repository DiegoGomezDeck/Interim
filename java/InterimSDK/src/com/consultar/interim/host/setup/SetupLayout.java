package com.consultar.interim.host.setup;

import com.consultar.interim.host.panels.EdgePanels;
import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;

public class SetupLayout {

   private static final double MARGIN           = 8;
   private static final double PADDING          = 14;
   private static final double HEADER_PADDING   = 8;
   private static final double LOWEST_HEADER    = 60;
   private static final double TITLE_HEIGHT     = 22;
   private static final double LINE_HEIGHT      = 16;
   private static final double BACK_WIDTH       = 92;
   private static final double BACK_HEIGHT      = 44;
   private static final double BACK_GAP         = 10;
   private static final double FOOT_TOP         = 2;
   private static final double SKIP_HEIGHT      = 52;
   private static final double GO_GAP           = 2;
   private static final double GO_HEIGHT        = 52;
   private static final double LOW_GO_HEIGHT    = 44;
   private static final double LOW_PANEL        = 500;
   private static final double BOTTOM           = 10;
   private static final double BOX_TITLE_HEIGHT = 33;
   private static final double BANNER_PADDING   = 10;
   private static final double OVER_THE_BUTTON  = 8;
   private static final double TAKE_HEIGHT      = 44;

   private final PageSize _panel;
   private final boolean  _hasBack;
   private final boolean  _hasStart;
   private final double   _bannerText;
   private final double   _settings;

   private double innerWidth() {
      return _panel.width() - SetupLayout.MARGIN;
   }

   private double textsHeight() {
      return SetupLayout.TITLE_HEIGHT + SetupLayout.LINE_HEIGHT + (_hasStart ? SetupLayout.LINE_HEIGHT : 0);
   }

   private double headerHeight() {
      return Math.max(SetupLayout.LOWEST_HEADER, textsHeight() + 2 * SetupLayout.HEADER_PADDING);
   }

   private double goHeight() {
      return _panel.height() <= SetupLayout.LOW_PANEL ? SetupLayout.LOW_GO_HEIGHT : SetupLayout.GO_HEIGHT;
   }

   private double footHeight() {
      return SetupLayout.FOOT_TOP + SetupLayout.SKIP_HEIGHT + SetupLayout.GO_GAP + goHeight() + SetupLayout.BOTTOM;
   }

   private PageRect textAt(double top, double height) {
      final double left = _hasBack ? backFrame().maxX() + SetupLayout.BACK_GAP : SetupLayout.MARGIN;
      return new PageRect(left, top, innerWidth() - left, height);
   }

   private PageRect asWideAsThePanel(double top, double height) {
      return new PageRect(-EdgePanels.OVERLAY_GRIP, top, _panel.width() + EdgePanels.OVERLAY_GRIP, height);
   }

   public SetupLayout(final PageSize panel, boolean hasBack, boolean hasStart, double bannerText, double settings) {
      _panel      = panel;
      _hasBack    = hasBack;
      _hasStart   = hasStart;
      _bannerText = bannerText;
      _settings   = settings;
   }

   public final PageRect headerFrame() {
      return asWideAsThePanel(0, headerHeight());
   }

   public final PageRect backFrame() {
      return new PageRect(0, (headerHeight() - SetupLayout.BACK_HEIGHT) / 2, _hasBack ? SetupLayout.BACK_WIDTH : 0, SetupLayout.BACK_HEIGHT);
   }

   public final PageRect titleFrame() {
      return textAt((headerHeight() - textsHeight()) / 2, SetupLayout.TITLE_HEIGHT);
   }

   public final PageRect roomFrame() {
      return textAt(titleFrame().maxY(), SetupLayout.LINE_HEIGHT);
   }

   public final PageRect startFrame() {
      return textAt(roomFrame().maxY(), _hasStart ? SetupLayout.LINE_HEIGHT : 0);
   }

   public final PageRect scrollFrame() {
      return new PageRect(0, headerHeight(), _panel.width(), _panel.height() - headerHeight() - footHeight());
   }

   public final PageRect bannerFrame() {
      return new PageRect(0, SetupLayout.MARGIN, innerWidth(), _bannerText > 0 ? takeFrame().maxY() + SetupLayout.BANNER_PADDING : 0);
   }

   public final PageRect bannerTextFrame() {
      return new PageRect(SetupLayout.PADDING, SetupLayout.BANNER_PADDING, innerWidth() - 2 * SetupLayout.PADDING, _bannerText);
   }

   public final PageRect takeFrame() {
      return new PageRect(SetupLayout.PADDING, bannerTextFrame().maxY() + SetupLayout.OVER_THE_BUTTON, innerWidth() - 2 * SetupLayout.PADDING,
            SetupLayout.TAKE_HEIGHT);
   }

   public final PageRect boxFrame() {
      final double top = _bannerText > 0 ? bannerFrame().maxY() + SetupLayout.MARGIN : SetupLayout.MARGIN;
      return new PageRect(0, top, innerWidth(), settingsFrame().maxY());
   }

   public final PageRect boxTitleFrame() {
      return new PageRect(0, 0, innerWidth(), SetupLayout.BOX_TITLE_HEIGHT);
   }

   public final PageRect settingsFrame() {
      return new PageRect(0, SetupLayout.BOX_TITLE_HEIGHT, innerWidth(), _settings);
   }

   public final double contentHeight() {
      return boxFrame().maxY() + SetupLayout.MARGIN;
   }

   public final PageRect footFrame() {
      return asWideAsThePanel(_panel.height() - footHeight(), footHeight());
   }

   public final PageRect skipFrame() {
      return new PageRect(SetupLayout.PADDING, footFrame().minY() + SetupLayout.FOOT_TOP, innerWidth() - 2 * SetupLayout.PADDING,
            SetupLayout.SKIP_HEIGHT);
   }

   public final PageRect goFrame() {
      return new PageRect(0, skipFrame().maxY() + SetupLayout.GO_GAP, innerWidth(), goHeight());
   }

   public void dispose() {
   }

}
