package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.shared.SharedMath;
import java.util.Arrays;
import java.util.List;

public class ThumbnailRows {

   private AltoPage   _page;
   private GroupRows  _focused;
   private double     _focusedZoom;
   private TitlePlace _focusedTitle;
   private TitlePlace _titles;
   private GroupRows  _rows;
   private RowLanes   _lanes;
   private boolean    _isBelow;

   private double widthOfTheFocused() {
      return _focused.widthAt(_focusedZoom, _focusedTitle, _lanes);
   }

   private double heightOfTheFocused() {
      return _focused.heightAt(_focusedZoom, _focusedTitle, _lanes);
   }

   private AltoPage areaBeyond(double gap) {
      final PageRect rect  = _page.rect();
      final double   right = _isBelow ? 0 : gap + widthOfTheFocused();
      final double   down  = _isBelow ? gap + heightOfTheFocused() : 0;
      return _page.withRect(new PageRect(rect.minX() + right, rect.minY() + down, rect.width() - right, rect.height() - down));
   }

   private AltoPage areaOfTheFocused(double gap) {
      final PageRect rect = _page.rect();
      return _page.withRect(_isBelow ? new PageRect(rect.minX(), rect.minY() + gap, rect.width(), heightOfTheFocused())
            : new PageRect(rect.minX() + gap, rect.minY(), widthOfTheFocused(), rect.height()));
   }

   private double evenGap(double zoom) {
      if (_isBelow) {
         return gapOfTheFocused(_page.rect().height() - heightOfTheFocused() - _rows.heightAt(zoom, _titles, _lanes), _rows.rows() + 1,
                                _focusedTitle.leastMarginAbove(), _titles.leastMarginAbove());
      }
      return gapOfTheFocused(_page.rect().width() - widthOfTheFocused() - _rows.widthAt(zoom, _titles, _lanes), _rows.longest() + 1,
                             _focusedTitle.leastMarginBeside(), _titles.leastMarginBeside());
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

   public ThumbnailRows(final AltoPage page, final GroupRows focused, double focusedZoom, final TitlePlace focusedTitle, final TitlePlace titles,
                        final GroupRows rows, final RowLanes lanes, boolean isBelow) {
      _page         = page;
      _focused      = focused;
      _focusedZoom  = focusedZoom;
      _focusedTitle = focusedTitle;
      _titles       = titles;
      _rows         = rows;
      _lanes        = lanes;
      _isBelow      = isBelow;
   }

   public static ThumbnailRows largest(final AltoPage page, final GroupRows focused, double focusedZoom, final TitlePlace focusedTitle,
                                       final List<GroupRows> arrangements, final RowLanes lanes) {
      ThumbnailRows largest = null;
      for (final GroupRows rows : arrangements) {
         for (final boolean isBelow : Arrays.asList(true, false)) {
            for (TitlePlace titles : Arrays.asList(page.titleBars().above(), page.titleBars().turned())) {
               final ThumbnailRows candidate = new ThumbnailRows(page, focused, focusedZoom, focusedTitle, titles, rows, lanes, isBelow);
               if (candidate.zoom() > 0 && (largest == null || candidate.isBetterThan(largest))) {
                  largest = candidate;
               }
            }
         }
      }
      return largest;
   }

   public final double zoom() {
      return _rows.zoomIn(areaBeyond(_isBelow ? _focusedTitle.gapAbove() - _focusedTitle.spaceAbove()
            : _focusedTitle.gapBeside() - _focusedTitle.spaceBeside()), _titles, _lanes);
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

   public final PageRect focusedGroup(double zoom) {
      return _focused.spreadIn(areaOfTheFocused(evenGap(zoom)), _focusedZoom, _focusedTitle, _lanes).get(0);
   }

   public final List<PageRect> groups(double zoom) {
      return _rows.spreadIn(areaBeyond(evenGap(zoom)), zoom, _titles, _lanes);
   }

   public void dispose() {
   }

}
