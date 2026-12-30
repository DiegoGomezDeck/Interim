package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import com.consultar.interim.host.help.*;

class StepsLeftTest {

   @Test
   void theHelpOfAnAltoThatStartedFromScratchIsWhole() {
      final String help = "<ol>\n  <li>One\n  </li>\n</ol>";
      assertEquals(help, new StepsLeft(help, "").fragment());
   }

}
