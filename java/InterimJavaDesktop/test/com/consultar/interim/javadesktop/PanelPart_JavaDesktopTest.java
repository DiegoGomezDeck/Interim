package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import javax.swing.*;
import org.junit.jupiter.api.*;

class PanelPart_JavaDesktopTest {

   private final JLabel                body = new JLabel("sheets");
   private final PanelPart_JavaDesktop part = new PanelPart_JavaDesktop("Printed sheets", body, true);

   @Test
   void itShowsItsNameOverItsBody() {
      assertEquals("▾ Printed sheets", part.header().getText());
      assertTrue(part.isOpen());
      assertTrue(body.isVisible());
   }

   @Test
   void aClickOnItsNameFoldsItAndAnotherUnfoldsIt() {
      part.header().doClick();
      assertFalse(part.isOpen());
      assertFalse(body.isVisible());
      assertEquals("▸ Printed sheets", part.header().getText());
      part.header().doClick();
      assertTrue(body.isVisible());
   }

   @Test
   void itCanBeRenamedAndTellADetailBesideItsName() {
      part.rename("Wait for the call");
      part.showDetail("2 sheets");
      assertEquals("▾ Wait for the call · 2 sheets", part.header().getText());
   }

}
