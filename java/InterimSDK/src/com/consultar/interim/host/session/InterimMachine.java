package com.consultar.interim.host.session;

import com.consultar.interim.dover.PrintedPage;

public abstract class InterimMachine implements InterimSessionHost {

   private final MillisClock _clock;

   protected InterimMachine(MillisClock clock) {
      _clock = clock;
   }

   public abstract void showPower(boolean on);

   public abstract void showSheet(int number, final PrintedPage sheet);

   public final void showWhatItStartsWith(final InterimSession session) {
      final PrintTray tray = session.printTray();
      showPower(!session.isOff());
      for (int index = 0; index < tray.pages(); index++) {
         showSheet(index + 1, tray.page(index));
      }
   }

   @Override
   public double nowMillis() {
      return _clock.nowMillis();
   }

   @Override
   public void pagePrinted(final PrintTray tray) {
      final int last = tray.pages();
      showSheet(last, tray.page(last - 1));
   }

   public void dispose() {
   }

}
