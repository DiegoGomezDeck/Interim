package com.consultar.interim.javadesktop;

import com.consultar.interim.host.session.*;

public class LaterAltoView_JavaDesktop implements AltoView_JavaDesktop {

   private static final String           NO_TITLE  = null;
   private static final int              NO_SHEETS = 0;
   private volatile AltoView_JavaDesktop _view     = new NoAltoView_JavaDesktop();
   private volatile String               _title    = NO_TITLE;
   private volatile boolean              _isOn     = true;
   private volatile int                  _sheets   = NO_SHEETS;

   public void showIn(final AltoView_JavaDesktop view) {
      if (_title != NO_TITLE) {
         view.showTitle(_title);
      }
      view.showPower(_isOn);
      if (_sheets != NO_SHEETS) {
         view.showSheets(_sheets);
      }
      view.showFrame();
      _view = view;
   }

   @Override
   public void showFrame() {
      _view.showFrame();
   }

   @Override
   public void showTitle(final String title) {
      _title = title;
      _view.showTitle(title);
   }

   @Override
   public void showPower(final boolean on) {
      _isOn = on;
      _view.showPower(on);
   }

   @Override
   public void showSheets(final int sheets) {
      _sheets = sheets;
      _view.showSheets(sheets);
   }

   @Override
   public void showSpeed(final Speed speed) {
      _view.showSpeed(speed);
   }

   @Override
   public void showHalt(final String reason, final long cycles) {
      _view.showHalt(reason, cycles);
   }

}
