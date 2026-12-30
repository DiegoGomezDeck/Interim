package com.consultar.interim.javadesktop;

import javax.swing.*;
import com.consultar.interim.host.panels.*;

public class RoomMenu_JavaDesktop {

   private static final String ROOM        = "Room";
   private static final String PAUSE       = "Pause";
   private static final String RESUME      = "Resume";
   private static final String POWER_OFF   = "Power off…";
   private static final String POWER_ON    = "Power on";
   private static final String NO_SHEETS   = "Printed sheets";
   private static final String ONE_SHEET   = "Open 1 printed sheet";
   private static final String MANY_SHEETS = "Open %d printed sheets";
   private static final String SAVE        = "Save snapshot…";

   private final JMenu     _menu    = new JMenu(ROOM);
   private final JMenuItem _pause   = new JMenuItem(PAUSE);
   private final JMenuItem _power   = new JMenuItem(POWER_OFF);
   private final JMenuItem _sheets  = new JMenuItem(NO_SHEETS);
   private int             _machine = 0;
   private boolean         _isOn    = true;

   public RoomMenu_JavaDesktop(final RoomControls_JavaDesktop controls) {
      _pause.addActionListener(event -> controls.pauseOrResume());
      _power.addActionListener(event -> controls.askForPower(!_isOn, _machine));
      _sheets.addActionListener(event -> controls.openSheets(_machine));
      _menu.add(_pause);
      _menu.add(_power);
      if (controls.anyAltoPrints()) {
         _menu.add(_sheets);
      }
      _menu.addSeparator();
      _menu.add(itemThatAsks(SAVE, controls::askToSaveASnapshot));
      waitForSheets();
   }

   private static JMenuItem itemThatAsks(final String text, final Runnable ask) {
      final JMenuItem item = new JMenuItem(text);
      item.addActionListener(event -> ask.run());
      return item;
   }

   public JMenu menu() {
      return _menu;
   }

   private void waitForSheets() {
      _sheets.setText(NO_SHEETS);
      _sheets.setEnabled(false);
   }

   public void showSheets(final int sheets) {
      _sheets.setText(sheets == 1 ? ONE_SHEET : MANY_SHEETS.formatted(sheets));
      _sheets.setEnabled(true);
   }

   public void showPaused(final boolean isPaused) {
      _pause.setText(isPaused ? RESUME : PAUSE);
   }

   public void showMachine(final int machine, final boolean on) {
      _machine = machine;
      _isOn    = on;
      _power.setText(on ? POWER_OFF : POWER_ON);
      _power.setEnabled(true);
      waitForSheets();
   }

   public void showOverview() {
      _power.setEnabled(false);
      waitForSheets();
   }

   public void offerTheLobby(final Runnable ask) {
      _menu.addSeparator();
      _menu.add(itemThatAsks(BackToLobby.confirmation() + "…", ask));
   }

}
