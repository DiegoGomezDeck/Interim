package com.consultar.interim.host.lobby;

import com.consultar.interim.display.FrameBuffer;
import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import com.consultar.interim.shared.SharedMath;

public class LobbyCardShape {

   private static final double LOWEST_UNCOVERED     = 1.0 / 3.0;
   private static final double PANEL_BLUR           = 0.005;
   private static final double SIDE_PADDING         = 16;
   private static final double TOP_PADDING          = 14;
   private static final double BOTTOM_PADDING       = 16;
   private static final double SMALL_SIDE_PADDING   = 11;
   private static final double SMALL_TOP_PADDING    = 9;
   private static final double SMALL_BOTTOM_PADDING = 11;

   private PageSize _size;
   private PageRect _panel;
   private double   _sidePadding;
   private double   _topPadding;
   private double   _bottomPadding;
   private boolean  _showsDescription;

   private LobbyCardShape(double width, double bodyHeight, double sidePadding, double topPadding, double bottomPadding, boolean showsDescription) {
      _size             = new PageSize(width, LobbyCardShape.uncoveredHeight(width, bodyHeight) + bodyHeight);
      _panel            = new PageRect(0, LobbyCardShape.uncoveredHeight(width, bodyHeight), width, bodyHeight);
      _sidePadding      = sidePadding;
      _topPadding       = topPadding;
      _bottomPadding    = bottomPadding;
      _showsDescription = showsDescription;
   }

   private static double altoScreenHeight(double width) {
      return SharedMath.round(width * FrameBuffer.HEIGHT / FrameBuffer.WIDTH);
   }

   private static double uncoveredHeight(double width, double bodyHeight) {
      return Math.max(SharedMath.round(width * LobbyCardShape.LOWEST_UNCOVERED), LobbyCardShape.altoScreenHeight(width) - bodyHeight);
   }

   public static LobbyCardShape large(double width, double bodyHeight) {
      return new LobbyCardShape(width, bodyHeight, LobbyCardShape.SIDE_PADDING, LobbyCardShape.TOP_PADDING, LobbyCardShape.BOTTOM_PADDING, true);
   }

   public static LobbyCardShape small(double width, double bodyHeight) {
      return new LobbyCardShape(width, bodyHeight, LobbyCardShape.SMALL_SIDE_PADDING, LobbyCardShape.SMALL_TOP_PADDING,
            LobbyCardShape.SMALL_BOTTOM_PADDING, false);
   }

   public final boolean showsDescription() {
      return _showsDescription;
   }

   public final double width() {
      return _size.width();
   }

   public final double height() {
      return _size.height();
   }

   public final PageRect thumbnailFrame() {
      return new PageRect(new PagePoint(0, 0), _size);
   }

   public final PageRect uncoveredThumbnailFrame() {
      return new PageRect(0, 0, width(), height() - _panel.height());
   }

   public final PageSize thumbnailOf(final PageSize screenshot) {
      return new PageSize(width(), SharedMath.round(width() * screenshot.height() / screenshot.width()));
   }

   public final PageRect panelFrame() {
      return _panel;
   }

   public final double panelBlur() {
      return width() * LobbyCardShape.PANEL_BLUR;
   }

   public final PagePoint textCorner() {
      return new PagePoint(_sidePadding, uncoveredThumbnailFrame().height() + _topPadding);
   }

   public final double bodyWidth() {
      return width() - 2 * _sidePadding;
   }

   public final double topPadding() {
      return _topPadding;
   }

   public final double bottomPadding() {
      return _bottomPadding;
   }

   public void dispose() {
   }

}
