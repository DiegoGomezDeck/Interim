package com.consultar.interim.javadesktop;

import java.awt.*;
import java.util.*;
import java.util.List;
import javax.swing.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.session.*;
import com.consultar.interim.shared.*;

public final class AltoCardPanel_JavaDesktop extends JPanel {

   private static final long   serialVersionUID = 1L;
   private static final String POWER_OFF        = "Power off";
   private static final String POWER_ON         = "Power on";
   private static final String MORE_COMMANDS    = "More commands";
   private static final String PRINTED_SHEETS   = "Printed sheets";
   private static final String THIS_ALTO        = "This Alto";
   private static final String NO_TURN          = "";
   private static final Color  MUTED            = new Color(0xD0D4DA);
   private static final Color  DANGER           = new Color(0xFF6666);
   private static final float  NAME_SIZE        = 17;
   private static final float  STATUS_SIZE      = 13;
   private static final int    INSET            = 8;

   private final int                   _machine;
   private final transient TurnGuide   _guide;
   private final transient AltoStatus  _status      = new AltoStatus();
   private final JLabel                _nameLabel;
   private final JLabel                _statusLabel = new JLabel();
   private final JButton               _aloneTile   = new JButton();
   private final JButton               _powerTile   = new JButton(POWER_OFF);
   private final HelpPane_JavaDesktop  _steps;
   private final PanelPart_JavaDesktop _turnPart;
   private final PanelPart_JavaDesktop _commandsPart;
   private final PrintTray_JavaDesktop _printTray;
   private final PanelPart_JavaDesktop _sheetsPart;
   private final PanelPart_JavaDesktop _altoPart;
   private boolean                     _isOn        = true;

   public AltoCardPanel_JavaDesktop(final Room room, final int machine, final TurnGuide guide, final AltoCardControls_JavaDesktop controls, final HelpListener_JavaDesktop listener) {
      final Run run = room.machine(machine).run();
      _machine      = machine;
      _guide        = guide;
      _nameLabel    = new JLabel(room.machine(machine).label());
      _steps        = new HelpPane_JavaDesktop(listener);
      _turnPart     = new PanelPart_JavaDesktop(NO_TURN, _steps, true);
      _commandsPart = new PanelPart_JavaDesktop(MORE_COMMANDS, paneOf(guide.moreCommands(machine), listener), true);
      _printTray    = new PrintTray_JavaDesktop(run.lastSheetOnTop(), () -> controls.openSheets(machine));
      _sheetsPart   = new PanelPart_JavaDesktop(PRINTED_SHEETS, _printTray, true);
      _altoPart     = new PanelPart_JavaDesktop(THIS_ALTO, paneOf(InfoHTML_JavaDesktop.of(linesOf(room, run)), listener), true);
      _aloneTile.addActionListener(event -> controls.toggleAlone(machine));
      _powerTile.addActionListener(event -> controls.askForPower(!_isOn, machine));
      _powerTile.setVisible(run.hasPowerButton());
      _turnPart.setVisible(false);
      _commandsPart.setVisible(!guide.moreCommands(machine).isEmpty());
      _sheetsPart.setVisible(run.prints());
      layOut();
      showAlone(false);
      showTheStatus();
      showTheSheets();
   }

   private static List<InfoLine> linesOf(final Room room, final Run run) {
      return room.size() == 1 ? InfoText.ofAltoWithoutItsHelp(run) : InfoText.ofAltoOfARoom(run);
   }

   private static HelpPane_JavaDesktop paneOf(final String html, final HelpListener_JavaDesktop listener) {
      final HelpPane_JavaDesktop pane = new HelpPane_JavaDesktop(listener);
      pane.show(html);
      return pane;
   }

   private void layOut() {
      final JPanel tiles = new JPanel(new GridLayout(1, 0, INSET, 0));
      tiles.setOpaque(false);
      tiles.add(_aloneTile);
      tiles.add(_powerTile);
      _nameLabel.setFont(_nameLabel.getFont().deriveFont(Font.BOLD, NAME_SIZE));
      _nameLabel.setForeground(Color.WHITE);
      _statusLabel.setFont(_statusLabel.getFont().deriveFont(Font.PLAIN, STATUS_SIZE));
      setOpaque(false);
      setLayout(new BoxLayout(this, BoxLayout.Y_AXIS));
      setBorder(BorderFactory.createEmptyBorder(INSET, INSET, INSET, INSET));
      for (final JComponent piece : List.of(_nameLabel, _statusLabel, tiles, _turnPart, _commandsPart, _sheetsPart, _altoPart)) {
         piece.setAlignmentX(Component.LEFT_ALIGNMENT);
         add(piece);
      }
   }

   public JLabel nameLabel() {
      return _nameLabel;
   }

   public JLabel statusLabel() {
      return _statusLabel;
   }

   public JButton aloneTile() {
      return _aloneTile;
   }

   public JButton powerTile() {
      return _powerTile;
   }

   public PanelPart_JavaDesktop turnPart() {
      return _turnPart;
   }

   public PanelPart_JavaDesktop sheetsPart() {
      return _sheetsPart;
   }

   public PanelPart_JavaDesktop altoPart() {
      return _altoPart;
   }

   public PrintTray_JavaDesktop printTray() {
      return _printTray;
   }

   public void showAlone(final boolean isAlone) {
      _aloneTile.setText(AloneText.tileWhen(isAlone));
      _aloneTile.setToolTipText(AloneText.offeredWhen(isAlone));
   }

   public void showPower(final boolean on) {
      _isOn = on;
      _powerTile.setText(on ? POWER_OFF : POWER_ON);
      _status.showPower(on);
      showTheStatus();
   }

   public void showSpeed(final Speed speed) {
      _status.showSpeed(speed);
      showTheStatus();
   }

   public void showHalt(final String reason, final long cycles) {
      _status.showHalt(reason, cycles);
      showTheStatus();
   }

   private void showTheStatus() {
      _statusLabel.setText(_status.text());
      _statusLabel.setForeground(_status.isWarning() ? DANGER : MUTED);
   }

   public void showSheets(final List<PrintedPage> sheets) {
      _printTray.showSheets(sheets);
      showTheSheets();
   }

   private void showTheSheets() {
      _sheetsPart.showDetail(_printTray.countText());
   }

   public void showTheTurn() {
      if (_guide.guides(_machine)) {
         _turnPart.rename(_guide.title(_machine));
         _steps.show(HelpLinks_JavaDesktop.of(_guide.steps(_machine)));
         _turnPart.setVisible(true);
         revalidate();
      }
   }

}
