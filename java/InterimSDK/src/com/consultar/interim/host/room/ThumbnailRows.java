package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.host.panels.PageSize;
import com.consultar.interim.shared.SharedMath;
import java.util.Arrays;
import java.util.List;

public class ThumbnailRows {

   private AltoPage   _page;
   private double     _focusedZoom;
   private TitlePlace _focusedTitle;
   private TitlePlace _titles;
   private ScreenRows _rows;
   private boolean    _isBelow;

   private AltoPage areaBeyond(double gap) {
      final PageRect rect    = _page.rect();
      final PageSize focused = _page.screenAt(_focusedZoom);
      final double   right   = _isBelow ? 0 : gap + focused.width();
      final double   down    = _isBelow ? gap + focused.height() : 0;
      return _page.withRect(new PageRect(rect.minX() + right, rect.minY() + down, rect.width() - right, rect.height() - down));
   }

   private double evenGap(double zoom) {
      final PageSize focused   = _page.screenAt(_focusedZoom);
      final PageSize thumbnail = _page.screenAt(zoom);
      if (_isBelow) {
         return gapOfTheFocused(_page.rect().height() - _focusedTitle.spaceAbove() - focused.height()
               - _rows.rows() * (_titles.spaceAbove() + thumbnail.height()), _rows.rows() + 1, _focusedTitle.leastMarginAbove(),
                                _titles.leastMarginAbove());
      }
      return gapOfTheFocused(_page.rect().width() - _focusedTitle.spaceBeside() - focused.width()
            - _rows.widest() * (_titles.spaceBeside() + thumbnail.width()), _rows.widest() + 1, _focusedTitle.leastMarginBeside(),
                             _titles.leastMarginBeside());
   }

   private double startOfTheFocused(double zoom) {
      return evenGap(zoom) + (_isBelow ? _focusedTitle.spaceAbove() : _focusedTitle.spaceBeside());
   }

   private double gapOfTheFocused(double black, int gapsOfTheThumbnails, double leastOfTheFocused, double leastOfAThumbnail) {
      final double even = black / (gapsOfTheThumbnails + 1);
      return Math.max(leastOfTheFocused, Math.min(even, black - gapsOfTheThumbnails * leastOfAThumbnail));
   }

   private double shownZoom() {
      return SharedMath.round(Math.min(zoom(), _focusedZoom) * GlobalMembersThumbnailRows.SAME_ZOOMS);
   }

   private boolean followsTheShapeOfThePage() {
      return _isBelow == (_page.rect().width() <= _page.rect().height());
   }

   public ThumbnailRows(final AltoPage page, double focusedZoom, final TitlePlace focusedTitle, final TitlePlace titles, final ScreenRows rows,
                        boolean isBelow) {
      _page         = page;
      _focusedZoom  = focusedZoom;
      _focusedTitle = focusedTitle;
      _titles       = titles;
      _rows         = rows;
      _isBelow      = isBelow;
   }

   public static ThumbnailRows largest(final AltoPage page, double focusedZoom, final TitlePlace focusedTitle, int thumbnails) {
      ThumbnailRows largest = null;
      for (final ScreenRows rows : ScreenRows.of(thumbnails)) {
         for (final boolean isBelow : Arrays.asList(true, false)) {
            for (TitlePlace titles : Arrays.asList(page.titleBars().above(), page.titleBars().turned())) {
               final ThumbnailRows candidate = new ThumbnailRows(page, focusedZoom, focusedTitle, titles, rows, isBelow);
               if (candidate.zoom() > 0 && (largest == null || candidate.isBetterThan(largest))) {
                  largest = candidate;
               }
            }
         }
      }
      return largest;
   }

   public final double zoom() {
      return _rows.zoomIn(areaBeyond(_isBelow ? _focusedTitle.gapAbove() : _focusedTitle.gapBeside()), _titles, RowLanes.none());
   }

   public final TitlePlace titles() {
      return _titles;
   }

   public final boolean isBetterThan(final ThumbnailRows other) {
      if (shownZoom() != other.shownZoom()) {
         return shownZoom() > other.shownZoom();
      }
      if (_titles.isTurned() != other._titles.isTurned()) {
         return other._titles.isTurned();
      }
      if (followsTheShapeOfThePage() != other.followsTheShapeOfThePage()) {
         return followsTheShapeOfThePage();
      }
      return _rows.rows() < other._rows.rows();
   }

   public final PageRect focusedFrame(double zoom) {
      final PageRect centred = _page.centredWithTitle(_focusedZoom, _focusedTitle);
      if (_isBelow) {
         return _page.placed(centred.minX(), _page.rect().minY() + startOfTheFocused(zoom), _focusedZoom);
      }
      return _page.placed(_page.rect().minX() + startOfTheFocused(zoom), centred.minY(), _focusedZoom);
   }

   public final List<PageRect> frames(double zoom) {
      return _rows.spreadIn(areaBeyond(startOfTheFocused(zoom)), zoom, _titles, RowLanes.none());
   }

   public void dispose() {
   }

}
