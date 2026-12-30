package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.shared.*;

class RunsOfTheRepositoryTest {

   @Test
   void everyRunCanBeRead() {
      final String resources = System.getProperty("interim.resources", "resources");
      assertEquals(List.of(), new RunCatalogue(new RunFolderFiles_JavaDesktop(resources + "/runs")).problems());
   }

}
