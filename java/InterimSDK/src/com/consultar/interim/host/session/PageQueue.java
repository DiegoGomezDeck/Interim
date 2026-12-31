package com.consultar.interim.host.session;

import com.consultar.interim.dover.PageSink;
import com.consultar.interim.dover.PrintedPage;
import java.util.ArrayList;

public class PageQueue implements PageSink {

   private ArrayList<PrintedPage> _pages;

   public PageQueue() {
      _pages = new ArrayList<>();
   }

   // public PageQueue(final PageQueue unused1) { /* no implementation */ }

   // public final PageQueue operator=(final PageQueue unused1) { /* no implementation */ }

   public void dispose() {
      for (final PrintedPage page : _pages) {
         if (page != null) {
            page.dispose();
         }
      }
   }

   @Override
   public void pagePrinted(final PrintedPage page) {
      _pages.add(new PrintedPage(page));
   }

   public final void deliverTo(PageSink sink) {
      for (final PrintedPage page : _pages) {
         sink.pagePrinted(page);
         if (page != null) {
            page.dispose();
         }
      }
      _pages.clear();
   }

}
