package com.consultar.interim.javadesktop;

import java.awt.*;
import java.awt.event.*;
import java.io.*;
import java.net.*;
import java.nio.file.*;
import java.util.*;
import java.util.List;
import java.util.function.*;
import javax.swing.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.host.screen.*;
import com.consultar.interim.host.session.*;
import com.consultar.interim.platform.snapshots.*;
import com.consultar.interim.shared.*;

public final class RoomWindow_JavaDesktop implements RoomControlsView_JavaDesktop, StageObserver_JavaDesktop, RoomCards_JavaDesktop, AltoCardControls_JavaDesktop, HelpListener_JavaDesktop {

   private static final String CANCEL         = "Cancel";
   private static final String INTERIM        = "Interim: ";
   private static final String PRINTED_SHEETS = "Printed sheets";
   private static final String NO_VIEWER      = "No application of this system opened the PDF of the printed sheets. It is in:";
   private static final String REPLACE        = "Replace";
   private static final String REPLACE_FILE   = "%s is already there. Replace it?";
   private static final int    CONFIRMED      = 0;
   private static final double OF_THE_DESK    = 0.9;
   private static final int    SIDE_WIDTH     = (int) AltoCardLayout.widthIn(Double.MAX_VALUE) + 16;
   private static final int    SCROLL_STEP    = 16;

   private final JFrame                    _window = new JFrame();
   private final String                    _roomTitle;
   private final RoomControls_JavaDesktop  _controls;
   private final RoomPanel_JavaDesktop     _panel;
   private final RoomMenu_JavaDesktop      _menu;
   private final ViewMenu_JavaDesktop      _viewMenu;
   private final ScreenSigns_JavaDesktop   _signs;
   private final RoomHelp_JavaDesktop      _help;
   private final RoomSidePanel_JavaDesktop _side;
   private final JScrollPane               _sideScroll;
   private final List<String>              _titles = new ArrayList<>();
   private final List<Boolean>             _isOn   = new ArrayList<>();
   private final List<Integer>             _sheets = new ArrayList<>();
   private RoomInput                       _input;
   private PointerCapture_JavaDesktop      _capture;

   private final class MachineView implements AltoView_JavaDesktop {

      private final int _machine;

      MachineView(final int machine) {
         _machine = machine;
      }

      @Override
      public void showFrame() {
         _panel.showFrame(_machine);
      }

      @Override
      public void showTitle(final String title) {
         SwingUtilities.invokeLater(() -> {
            _titles.set(_machine, title);
            showTheTitle();
         });
      }

      @Override
      public void showPower(final boolean on) {
         SwingUtilities.invokeLater(() -> {
            _isOn.set(_machine, on);
            _panel.showPower(_machine, on);
            _side.card(_machine).showPower(on);
            _signs.showPower(_machine, on);
            showTheMachine();
            giveTheAltoTheKeyboard();
         });
      }

      @Override
      public void showSpeed(final Speed speed) {
         final Speed measured = new Speed(speed);
         SwingUtilities.invokeLater(() -> {
            _panel.showSpeed(_machine, measured);
            _side.card(_machine).showSpeed(measured);
         });
      }

      @Override
      public void showHalt(final String reason, final long cycles) {
         SwingUtilities.invokeLater(() -> _side.card(_machine).showHalt(reason, cycles));
      }

      @Override
      public void showSheets(final int sheets) {
         SwingUtilities.invokeLater(() -> {
            _sheets.set(_machine, sheets);
            _side.card(_machine).showSheets(_controls.sheetsOf(_machine));
            showTheMachine();
         });
      }

   }

   public RoomWindow_JavaDesktop(final Room room, final RunningRoom running, final List<AltoScreen> screens, final RoomControls_JavaDesktop controls, final BackgroundPainter_JavaDesktop background, final RoomHelp_JavaDesktop help) {
      final List<String> labels = labelsOf(room);
      _roomTitle  = INTERIM + room.name();
      _controls   = controls;
      _help       = help;
      _panel      = new RoomPanel_JavaDesktop(running.stage(), screens, labels, background);
      _menu       = new RoomMenu_JavaDesktop(controls);
      _viewMenu   = new ViewMenu_JavaDesktop(_panel, room.size());
      _signs      = new ScreenSigns_JavaDesktop(controls, room.size());
      _side       = new RoomSidePanel_JavaDesktop(room, help, this, this);
      _sideScroll = SmoothWheel_JavaDesktop.on(new JScrollPane(_side, ScrollPaneConstants.VERTICAL_SCROLLBAR_AS_NEEDED, ScrollPaneConstants.HORIZONTAL_SCROLLBAR_NEVER));
      for (final String label : labels) {
         _titles.add(INTERIM + label);
         _isOn.add(true);
         _sheets.add(0);
      }
      _signs.placeOn(_panel);
      _panel.observeWith(this);
      _panel.openCardsWith(this);
      _panel.showPanelButton(true);
      _panel.setPreferredSize(sizeToOpen(running.stage()));
      _side.whenOpenedOrClosed(this::showThePanel);
      _sideScroll.setPreferredSize(new Dimension(SIDE_WIDTH, 0));
      _sideScroll.setBorder(BorderFactory.createEmptyBorder());
      _sideScroll.getVerticalScrollBar().setUnitIncrement(SCROLL_STEP);
      _sideScroll.setVisible(false);
      _window.setJMenuBar(menuBarWith(_menu.menu(), _viewMenu.menu()));
      _window.setDefaultCloseOperation(WindowConstants.EXIT_ON_CLOSE);
      _window.add(_panel, BorderLayout.CENTER);
      _window.add(_sideScroll, BorderLayout.EAST);
      _window.pack();
      takeTheInput(running.input());
      stageChanged();
      _window.setVisible(true);
      _panel.requestFocusInWindow();
   }

   private static List<String> labelsOf(final Room room) {
      final List<String> labels = new ArrayList<>();
      for (int machine = 0; machine < room.size(); machine++) {
         labels.add(room.machine(machine).label());
      }
      return labels;
   }

   private static Dimension sizeToOpen(final RoomStage stage) {
      final Rectangle desk = GraphicsEnvironment.getLocalGraphicsEnvironment().getMaximumWindowBounds();
      final PageSize  size = RoomSizes_JavaDesktop.toOpen(stage, new PageSize(Math.floor(desk.width * OF_THE_DESK), Math.floor(desk.height * OF_THE_DESK)));
      return new Dimension((int) size.width(), (int) size.height());
   }

   private static JMenuBar menuBarWith(final JMenu... menus) {
      final JMenuBar bar = new JMenuBar();
      for (final JMenu menu : menus) {
         bar.add(menu);
      }
      return bar;
   }

   private void takeTheInput(final RoomInput input) {
      _input = input;
      final ModifierKeys_JavaDesktop keys = new ModifierKeys_JavaDesktop(input);
      _capture = new PointerCapture_JavaDesktop(input, keys, new RobotPointerWarp_JavaDesktop(_panel));
      final RoomClicks_JavaDesktop clicks = new RoomClicks_JavaDesktop(_panel, _capture);
      _panel.setFocusable(true);
      _panel.setFocusTraversalKeysEnabled(false);
      _panel.addMouseListener(clicks);
      _panel.addMouseMotionListener(clicks);
      _panel.addMouseWheelListener(new RoomWheel_JavaDesktop(_panel));
      _panel.addKeyListener(new KeyboardInput_JavaDesktop(keys, _capture));
      _window.addWindowFocusListener(new WindowAdapter() {

         @Override
         public void windowLostFocus(final WindowEvent event) {
            _capture.focusLost();
         }

      });
   }

   public AltoView_JavaDesktop viewOf(final int machine) {
      return new MachineView(machine);
   }

   private void giveTheAltoTheKeyboard() {
      _panel.requestFocusInWindow();
   }

   private Integer shownMachine() {
      return _panel.stage().focused();
   }

   private void showTheTitle() {
      final Integer shown = shownMachine();
      _window.setTitle(shown != null ? _titles.get(shown) : _roomTitle);
   }

   private void showTheMachine() {
      final Integer shown = shownMachine();
      if (shown != null) {
         _menu.showMachine(shown, _isOn.get(shown));
         showTheSheetsOf(shown);
      }
      else {
         _menu.showOverview();
      }
   }

   private void showTheSheetsOf(final int machine) {
      final int sheets = _sheets.get(machine);
      if (sheets > 0) {
         _menu.showSheets(sheets);
      }
   }

   @Override
   public void stageChanged() {
      showTheTitle();
      showTheMachine();
      _viewMenu.showInTheOverview(_panel.isInTheOverview());
      _viewMenu.showAlone(_panel.isAlone());
      _side.followTheFocus(shownMachine());
      for (int machine = 0; machine < _titles.size(); machine++) {
         _side.card(machine).showAlone(_panel.isAlone());
      }
   }

   private void showThePanel(final boolean isOpen) {
      _sideScroll.setVisible(isOpen);
      _panel.showPanelButton(!isOpen);
      _window.getContentPane().revalidate();
      giveTheAltoTheKeyboard();
   }

   @Override
   public void toggleCard(final int machine) {
      _side.toggleCard(machine);
   }

   @Override
   public void toggleThePanel() {
      _side.toggleThePanel(shownMachine());
   }

   @Override
   public void toggleAlone(final int machine) {
      _panel.toggleAloneOf(machine);
      giveTheAltoTheKeyboard();
   }

   @Override
   public void askForPower(final boolean on, final int machine) {
      _controls.askForPower(on, machine);
   }

   @Override
   public void openSheets(final int machine) {
      _controls.openSheets(machine);
   }

   @Override
   public void type(final int machine, final String typed) {
      _panel.focus(machine);
      _input.paste(typed);
      giveTheAltoTheKeyboard();
   }

   @Override
   public void goToTheTurn(final int turn) {
      final TurnGuide guide = _help.guide();
      if (guide.has(turn)) {
         guide.goTo(turn);
         _panel.focus(guide.machineOf(turn));
         _side.openOnTheCardOf(guide.machineOf(turn));
      }
   }

   @Override
   public void browse(final String site) {
      if (Desktop.isDesktopSupported() && Desktop.getDesktop().isSupported(Desktop.Action.BROWSE)) {
         try {
            Desktop.getDesktop().browse(new URI(site));
         }
         catch (final IOException | URISyntaxException unopened) {
            System.err.println("The help could not open " + site + ": " + unopened.getMessage());
         }
      }
   }

   @Override
   public void showPaused(final boolean isPaused) {
      _menu.showPaused(isPaused);
      _signs.showPaused(isPaused);
      if (isPaused) {
         _capture.release();
      }
      giveTheAltoTheKeyboard();
   }

   @Override
   public void ask(final String question, final String warning, final String confirmation, final Runnable confirmed) {
      final Object[] answers = { confirmation, CANCEL };
      final Object[] words   = { question, warning };
      _capture.release();
      if (JOptionPane.showOptionDialog(_window, words, question, JOptionPane.YES_NO_OPTION, JOptionPane.WARNING_MESSAGE, null, answers, CANCEL) == CONFIRMED) {
         confirmed.run();
      }
      giveTheAltoTheKeyboard();
   }

   @Override
   public void tellWhereTheSheetsAre(final Path pdf) {
      final Object[] words = { NO_VIEWER, pdf };
      _capture.release();
      JOptionPane.showMessageDialog(_window, words, PRINTED_SHEETS, JOptionPane.INFORMATION_MESSAGE);
      giveTheAltoTheKeyboard();
   }

   @Override
   public void tell(final String title, final String reason) {
      _capture.release();
      JOptionPane.showMessageDialog(_window, reason, title, JOptionPane.WARNING_MESSAGE);
      giveTheAltoTheKeyboard();
   }

   @Override
   public void askWhereToSave(final String proposal, final BiConsumer<String, SnapshotContents> save) {
      final SaveSnapshotChooser_JavaDesktop chooser = new SaveSnapshotChooser_JavaDesktop(proposal);
      _capture.release();
      chooser.chosenIn(_window).filter(this::mayBeWritten).ifPresent(path -> save.accept(path, chooser.contents()));
      giveTheAltoTheKeyboard();
   }

   private boolean mayBeWritten(final String path) {
      final Path     file    = Paths.get(path);
      final Object[] answers = { REPLACE, CANCEL };
      return !Files.exists(file) || JOptionPane.showOptionDialog(_window, REPLACE_FILE.formatted(file.getFileName()), REPLACE, JOptionPane.YES_NO_OPTION, JOptionPane.WARNING_MESSAGE, null, answers, CANCEL) == CONFIRMED;
   }

   public void offerTheLobby(final Runnable leave) {
      final Runnable ask = () -> _controls.askForTheLobby(leave);
      _menu.offerTheLobby(ask);
      _window.setDefaultCloseOperation(WindowConstants.DO_NOTHING_ON_CLOSE);
      _window.addWindowListener(new WindowAdapter() {

         @Override
         public void windowClosing(final WindowEvent event) {
            ask.run();
         }

      });
   }

   public void close() {
      _window.dispose();
   }

}
