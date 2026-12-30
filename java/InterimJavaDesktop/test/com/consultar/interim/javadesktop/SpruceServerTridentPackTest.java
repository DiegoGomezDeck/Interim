package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;
import static org.junit.jupiter.api.Assumptions.*;

import java.nio.file.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.disk.*;
import com.consultar.interim.platform.files.*;

class SpruceServerTridentPackTest {

   private static final Path SPRUCE_SERVER = XmsmallResources.RESTRICTED.resolve("disks/trident/spruce-server.dsk300");

   private static TridentPackFile spruceServer() {
      assumeTrue(Files.isRegularFile(SPRUCE_SERVER), "no " + SPRUCE_SERVER + ": run ./fetch-resources.sh spruce-server-trident");
      return new TridentPackFile(SPRUCE_SERVER.toString());
   }

   @Test
   void theHeaderOfTheFirstSectorNamesCylinder0AndHead0AndTheHeaderAtCylinder2Head3NamesThemAsContrAlto2ReadsThem() {
      final TridentPackFile pack = spruceServer();
      assertEquals(0, pack.read(0, 0, 0, DiskRecord.HEADER, 0));
      assertEquals(010, pack.read(0, 0, 0, DiskRecord.HEADER, 1));
      assertEquals(2, pack.read(2, 3, 4, DiskRecord.HEADER, 0));
      assertEquals(01403, pack.read(2, 3, 4, DiskRecord.HEADER, 1));
   }

   @Test
   void thePackHoldsTheHeadersAndLabelsOfIts139365SectorsAndThe20142DataRecordsThatAreNotAll0In44595576BytesNot289043010() {
      assertEquals(44595576, spruceServer().heldBytes());
   }

}
