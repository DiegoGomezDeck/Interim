package com.consultar.interim.host.session;

import com.consultar.interim.dover.PageSink;
import com.consultar.interim.dover.PrintedPage;
import com.consultar.interim.shared.Run;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class PrintTray implements PageSink {

   private final PrintTrayListener _listener;
   private ArrayList<PrintedPage>  _pages;

   public PrintTray(PrintTrayListener listener) {
      _listener = listener;
      _pages    = new ArrayList<>();
   }

   // public PrintTray(final PrintTray unused1) { /* no implementation */ }

   // public final PrintTray operator=(final PrintTray unused1) { /* no implementation */ }

   public void dispose() {
      for (final PrintedPage page : _pages) {
         if (page != null) {
            page.dispose();
         }
      }
   }

   @Override
   public void pagePrinted(final PrintedPage page) {
      putBack(page);
      _listener.pagePrinted(this);
   }

   public final void putBack(final PrintedPage page) {
      _pages.add(new PrintedPage(page));
   }

   public final int pages() {
      return SharedConversions.toInt(_pages.size());
   }

   public final PrintedPage page(int index) {
      return _pages.get(SharedConversions.toIndex(index));
   }

   public final List<PrintedPage> sheetsPrintedBy(final Run run) {
      ArrayList<PrintedPage> sheets = new ArrayList<>();
      final int              last   = pages() - 1;
      for (int index = 0; index <= last; index++) {
         sheets.add(page(run.lastSheetOnTop() ? last - index : index));
      }
      return sheets;
   }

}
