package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;
import static org.junit.jupiter.api.Assumptions.*;

import java.awt.*;
import java.nio.file.*;
import org.junit.jupiter.api.*;

class SystemViewer_JavaDesktopTest {

   @Test
   void withNoDesktopItSaysThatItDoesNotOpenTheDocumentInsteadOfFailing() {
      assumeFalse(Desktop.isDesktopSupported());
      assertFalse(new SystemViewer_JavaDesktop().opens(Paths.get("spruce-print.pdf")));
   }

}
