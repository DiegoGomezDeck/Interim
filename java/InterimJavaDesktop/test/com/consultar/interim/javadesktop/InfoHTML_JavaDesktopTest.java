package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.panels.*;

class InfoHTML_JavaDesktopTest {

   private static InfoLine lineOf(final InfoStyle style, final MarkedRun... runs) {
      return new InfoLine(style, List.of(runs));
   }

   @Test
   void eachLineOfTheSharedInfoTextIsAParagraphWithItsCodeMarked() {
      assertEquals("<html><body><p>Type <code>ftp</code> &amp; go</p></body></html>", InfoHTML_JavaDesktop.of(List.of(lineOf(InfoStyle.DESCRIPTION, new MarkedRun("Type ", false), new MarkedRun("ftp", true), new MarkedRun(" & go", false)))));
   }

   @Test
   void aHeadingIsInCapitalsAsOnIOS() {
      assertEquals("<html><body><h4>PACKS AND PROMS</h4></body></html>", InfoHTML_JavaDesktop.of(List.of(lineOf(InfoStyle.HEADING, new MarkedRun("Packs and PROMs", false)))));
   }

   @Test
   void aFieldShowsItsNameMutedBeforeItsValue() {
      assertEquals("<html><body><p><font color=\"#9aa1ab\">Model</font>&nbsp;&nbsp;Alto II XM</p></body></html>", InfoHTML_JavaDesktop.of(List.of(lineOf(InfoStyle.FIELD, new MarkedRun("Model", false), new MarkedRun("Alto II XM", false)))));
   }

   @Test
   void theSharedTextOfAnAltoShowsItsModelAndDrives() {
      final String html = InfoHTML_JavaDesktop.of(InfoText.ofAltoWithoutItsHelp(XmsmallResources.committedRun("xmsmall")));
      assertTrue(html.contains(">Model</font>"));
      assertTrue(html.contains(">Drive 0</font>"));
   }

}
