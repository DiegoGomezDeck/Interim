package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.geom.*;
import java.util.*;
import java.util.List;
import javax.swing.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.host.screen.*;
import com.consultar.interim.host.session.*;

public class RoomPanel_JavaDesktop extends JPanel implements RoomTaps_JavaDesktop, RoomLook_JavaDesktop, RoomZoom_JavaDesktop {

   private static final long   serialVersionUID = 1L;
   private static final int    BLACK_LINE       = 2;
   private static final Color  BLACK            = Color.BLACK;
   private static final Color  VEIL             = new Color(0, 0, 0, 166);
   private static final Color  VEIL_EDGE        = new Color(255, 255, 255, 153);
   private static final double PANEL_ICON       = 22;
   private static final double ICON_BOX         = 24;
   private static final float  ICON_LINE        = 2;

   private static final class NoRoomCards implements RoomCards_JavaDesktop {

      @Override
      public void toggleCard(final int machine) {
      }

      @Override
      public void toggleThePanel() {
      }

   }

   private final transient RoomStage                     _stage;
   private final transient List<AltoScreen>              _screens;
   private final transient List<ScreenImage_JavaDesktop> _images         = new ArrayList<>();
   private final transient List<AltoTitle_JavaDesktop>   _titles         = new ArrayList<>();
   private final transient RoomPainter_JavaDesktop       _painter;
   private final transient RoomPicture_JavaDesktop       _picture;
   private final transient TitleBarPainter_JavaDesktop   _titleBars      = new TitleBarPainter_JavaDesktop();
   private transient StageObserver_JavaDesktop           _observer       = () -> {};
   private transient RoomCards_JavaDesktop               _cards          = new NoRoomCards();
   private boolean                                       _hasPanelButton = false;
   private boolean                                       _hasTitleBars   = true;
   private double                                        _scale          = 1;
   private transient volatile ScreenPlacement            _placement;
   private volatile Rectangle[]                          _shownScreens;

   public RoomPanel_JavaDesktop(final RoomStage stage, final List<AltoScreen> screens, final List<String> labels, final BackgroundPainter_JavaDesktop background) {
      _stage   = stage;
      _screens = List.copyOf(screens);
      _painter = new RoomPainter_JavaDesktop(labels);
      _picture = new RoomPicture_JavaDesktop(_painter, background, stage);
      for (final String label : labels) {
         _titles.add(new AltoTitle_JavaDesktop(label));
      }
      for (final AltoScreen screen : _screens) {
         final ScreenImage_JavaDesktop image = new ScreenImage_JavaDesktop();
         image.paint(screen);
         _images.add(image);
      }
      placeTheScreens();
   }

   public void observeWith(final StageObserver_JavaDesktop observer) {
      _observer = observer;
   }

   public void openCardsWith(final RoomCards_JavaDesktop cards) {
      _cards = cards;
   }

   @Override
   public void setBounds(final int x, final int y, final int width, final int height) {
      super.setBounds(x, y, width, height);
      fitTheStage();
   }

   private void fitTheStage() {
      final PageRect page = new PageRect(0, 0, getWidth(), getHeight());
      _stage.resize(page, page, _scale);
      _stage.showTitleBars(_hasTitleBars);
      _picture.stageChanged();
      placeTheScreens();
   }

   private void placeTheScreens() {
      final ScreenPlacement placement = _stage.placement();
      final Rectangle[]     shown     = new Rectangle[_screens.size()];
      for (final int machine : placement.screens().keySet()) {
         shown[machine] = rectangleOf(placement.frameOf(machine));
      }
      _placement    = placement;
      _shownScreens = shown;
   }

   private void stageChanged() {
      _picture.stageChanged();
      placeTheScreens();
      revalidate();
      repaint();
      _observer.stageChanged();
   }

   public void showFrame(final int machine) {
      final Rectangle screen = _shownScreens[machine];
      if (screen != null) {
         _images.get(machine).paint(_screens.get(machine));
         repaint(screen);
      }
   }

   public void showSpeed(final int machine, final Speed speed) {
      _titles.get(machine).showSpeed(speed);
      repaintTheTitleOf(machine);
   }

   public void showPower(final int machine, final boolean on) {
      if (!on) {
         _titles.get(machine).clearSpeed();
         repaintTheTitleOf(machine);
      }
   }

   private void repaintTheTitleOf(final int machine) {
      if (_placement.shows(machine)) {
         repaint(rectangleOf(_placement.titleOf(machine)));
      }
   }

   public RoomStage stage() {
      return _stage;
   }

   public PageRect screenFrameOf(final int machine) {
      return _placement.frameOf(machine);
   }

   public PageRect titleFrameOf(final int machine) {
      return _placement.titleOf(machine);
   }

   public PageRect monitorFrameOf(final int machine) {
      return _placement.framesOf(machine).monitor();
   }

   public boolean shows(final int machine) {
      return _placement.shows(machine);
   }

   public boolean isFocused(final int machine) {
      return Objects.equals(_stage.focused(), machine);
   }

   @Override
   public boolean isOnTheFocusedScreen(final int x, final int y) {
      final Integer focused = _stage.focused();
      return (focused != null) && screenFrameOf(focused).contains(new PagePoint(x, y));
   }

   @Override
   public void tap(final int x, final int y) {
      final PagePoint point  = new PagePoint(x, y);
      final Integer   titled = titleBarAt(point);
      if (_hasPanelButton && _stage.panelButton().contains(point)) {
         _cards.toggleThePanel();
         return;
      }
      if (titled != null) {
         tapTheTitleBarOf(titled, point);
         return;
      }
      if (_stage.tap(point)) {
         stageChanged();
      }
   }

   private boolean showsTitleBars() {
      return _hasTitleBars && !_stage.hasNamesOnTheMonitors();
   }

   private Integer titleBarAt(final PagePoint point) {
      if (showsTitleBars()) {
         for (final int machine : _placement.screens().keySet()) {
            if (_placement.titleOf(machine).contains(point)) {
               return machine;
            }
         }
      }
      return null;
   }

   private void tapTheTitleBarOf(final int machine, final PagePoint point) {
      if (aloneButtonOf(machine).contains(point)) {
         toggleAloneOf(machine);
         return;
      }
      _cards.toggleCard(machine);
   }

   public PageRect aloneButtonOf(final int machine) {
      final PageRect bar    = _placement.titleOf(machine);
      final boolean  turned = _placement.hasTurnedTitle(machine);
      final PageRect along  = new AltoTitleLayout(turned ? new PageSize(bar.height(), bar.width()) : new PageSize(bar.width(), bar.height()), 0).aloneFrame();
      if (turned) {
         return new PageRect(bar.minX() + along.minY(), bar.maxY() - along.maxX(), along.height(), along.width());
      }
      return new PageRect(bar.minX() + along.minX(), bar.minY() + along.minY(), along.width(), along.height());
   }

   @Override
   public void turn(final PinchTurn turn, final int x, final int y) {
      if (_stage.turn(turn, new PagePoint(x, y))) {
         stageChanged();
      }
   }

   @Override
   public void showOverview() {
      _stage.showOverview();
      stageChanged();
   }

   @Override
   public void choosePortrait(final AltoPortrait portrait) {
      _stage.choosePortrait(portrait);
      stageChanged();
   }

   @Override
   public void showTitleBars(final boolean shown) {
      _hasTitleBars = shown;
      _stage.showTitleBars(shown);
      stageChanged();
   }

   public void focus(final int machine) {
      if (_stage.focus(machine)) {
         stageChanged();
      }
   }

   public void toggleAloneOf(final int machine) {
      _stage.toggleAlone(machine);
      stageChanged();
   }

   public void showPanelButton(final boolean shown) {
      _hasPanelButton = shown;
      _stage.showPanelButton(shown);
      stageChanged();
   }

   @Override
   public void toggleAlone() {
      final Integer focused = _stage.focused();
      if (focused != null) {
         _stage.toggleAlone(focused);
         stageChanged();
      }
   }

   public boolean isInTheOverview() {
      return _stage.stop() == RoomStop.OVERVIEW;
   }

   public boolean isAlone() {
      return _stage.stop() == RoomStop.ALONE;
   }

   static Rectangle rectangleOf(final PageRect frame) {
      final int left = (int) Math.round(frame.minX());
      final int top  = (int) Math.round(frame.minY());
      return new Rectangle(left, top, (int) Math.round(frame.maxX()) - left, (int) Math.round(frame.maxY()) - top);
   }

   private static double scaleOf(final Graphics2D graphics) {
      return graphics.getTransform().getScaleX();
   }

   @Override
   protected void paintComponent(final Graphics graphics) {
      final Graphics2D canvas = (Graphics2D) graphics;
      if (scaleOf(canvas) != _scale) {
         _scale = scaleOf(canvas);
         fitTheStage();
      }
      _picture.paint(canvas, getWidth(), getHeight(), _scale);
      final ScreenPlacement placement = _placement;
      for (final int machine : placement.screens().keySet()) {
         paintScreen(canvas, machine, placement.frameOf(machine));
      }
      _painter.paintStickers(canvas, _stage);
      if (showsTitleBars()) {
         paintTitleBars(canvas, placement);
      }
      if (_hasPanelButton) {
         paintThePanelButton(canvas, _stage.panelButton());
      }
   }

   private static void paintThePanelButton(final Graphics2D canvas, final PageRect frame) {
      final Graphics2D       smooth = SmoothGraphics_JavaDesktop.over(canvas);
      final Ellipse2D.Double round  = new Ellipse2D.Double(frame.minX(), frame.minY(), frame.width(), frame.height());
      smooth.setColor(VEIL);
      smooth.fill(round);
      smooth.setColor(VEIL_EDGE);
      smooth.draw(round);
      smooth.translate(frame.midX() - (PANEL_ICON / 2), frame.midY() - (PANEL_ICON / 2));
      smooth.scale(PANEL_ICON / ICON_BOX, PANEL_ICON / ICON_BOX);
      smooth.setColor(Color.WHITE);
      smooth.setStroke(new BasicStroke(ICON_LINE, BasicStroke.CAP_ROUND, BasicStroke.JOIN_ROUND));
      smooth.draw(RoomIcons_JavaDesktop.PANEL);
      smooth.dispose();
   }

   private void paintScreen(final Graphics2D canvas, final int machine, final PageRect frame) {
      final Rectangle  screen  = rectangleOf(frame);
      final Graphics2D painted = (Graphics2D) canvas.create();
      painted.setColor(BLACK);
      painted.fillRect(screen.x - BLACK_LINE, screen.y - BLACK_LINE, screen.width + (2 * BLACK_LINE), screen.height + (2 * BLACK_LINE));
      painted.setRenderingHint(RenderingHints.KEY_INTERPOLATION, interpolationAt(_placement.zoom() * _scale));
      painted.drawImage(_images.get(machine).image(), screen.x, screen.y, screen.width, screen.height, null);
      painted.dispose();
   }

   private static Object interpolationAt(final double pixelsPerAltoPixel) {
      return pixelsPerAltoPixel == Math.rint(pixelsPerAltoPixel) ? RenderingHints.VALUE_INTERPOLATION_NEAREST_NEIGHBOR : RenderingHints.VALUE_INTERPOLATION_BILINEAR;
   }

   private void paintTitleBars(final Graphics2D canvas, final ScreenPlacement placement) {
      final Graphics2D smooth = SmoothGraphics_JavaDesktop.over(canvas);
      for (final int machine : placement.screens().keySet()) {
         _titleBars.paint(smooth, _titles.get(machine), placement.titleOf(machine), placement.hasTurnedTitle(machine), isFocused(machine), isAlone());
      }
      smooth.dispose();
   }

}
