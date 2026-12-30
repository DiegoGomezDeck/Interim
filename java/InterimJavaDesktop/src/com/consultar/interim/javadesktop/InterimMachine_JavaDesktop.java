package com.consultar.interim.javadesktop;

import com.consultar.interim.dover.*;
import com.consultar.interim.host.activity.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.host.session.*;

public class InterimMachine_JavaDesktop extends InterimMachine implements RunningMachine {

   private static final String INTERIM    = "Interim: ";
   private static final String SEPARATOR  = " · ";
   private static final String MEGACYCLES = " Mcycles/s";
   private static final String REAL_TIME  = "× real time";
   private static final String NO_TITLE   = "";
   private static final double MILLION    = 1000000;
   private static final int    TENTHS     = 1;
   private static final int    HUNDREDTHS = 2;

   private final String         _name;
   private final StringBuilder  _title   = new StringBuilder();
   private final StringBuilder  _speed   = new StringBuilder();
   private AltoView_JavaDesktop _view    = new NoAltoView_JavaDesktop();
   private InterimSession       _session = null;
   private String               _shown   = NO_TITLE;
   private String               _power   = "";
   private String               _halt    = "";

   public InterimMachine_JavaDesktop(final MillisClock clock, final String name) {
      super(clock);
      _name = name;
   }

   private void writeSpeed(final Speed speed) {
      _speed.setLength(0);
      _speed.append(SEPARATOR);
      DecimalText_JavaDesktop.appendTo(_speed, speed.cyclesPerSecond() / MILLION, TENTHS);
      _speed.append(MEGACYCLES).append(SEPARATOR);
      DecimalText_JavaDesktop.appendTo(_speed, speed.realTimeRatio(), HUNDREDTHS);
      _speed.append(REAL_TIME);
   }

   private void showTitle() {
      _title.setLength(0);
      _title.append(INTERIM).append(_name).append(_power).append(_speed).append(_halt);
      if (!_shown.contentEquals(_title)) {
         _shown = _title.toString();
         _view.showTitle(_shown);
      }
   }

   public void showIn(final AltoView_JavaDesktop view, final InterimSession session) {
      _view    = view;
      _session = session;
      _shown   = NO_TITLE;
      showWhatItStartsWith(session);
   }

   @Override
   public void dispose() {
   }

   @Override
   public InterimSession session() {
      return _session;
   }

   @Override
   public void showPower(final boolean on) {
      _view.showFrame();
      _power = on ? "" : SEPARATOR + "off";
      _halt  = "";
      _speed.setLength(0);
      showTitle();
      _view.showPower(on);
   }

   @Override
   public void showSheet(final int number, final PrintedPage sheet) {
      _view.showSheets(number);
   }

   @Override
   public void showFrame() {
      _view.showFrame();
   }

   @Override
   public void showSpeed(final Speed speed) {
      writeSpeed(speed);
      showTitle();
      _view.showSpeed(speed);
   }

   @Override
   public void showActivity(final AltoHardwareActivity activity, final boolean halted) {
   }

   @Override
   public void showHalt(final String reason, final long cycles) {
      _halt = SEPARATOR + "halted: " + reason;
      showTitle();
      _view.showHalt(reason, cycles);
   }

}
