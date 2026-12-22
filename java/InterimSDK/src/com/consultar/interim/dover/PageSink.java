package com.consultar.interim.dover;

public interface PageSink {

   void dispose();

   void pagePrinted(final PrintedPage page);

}
