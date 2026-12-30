package com.consultar.interim.javadesktop;

import java.io.*;
import java.util.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.printing.*;

class SheetsPDFBytes {

   static byte[] of(final List<PrintedPage> sheets) {
      final ByteArrayOutputStream bytes = new ByteArrayOutputStream();
      SheetsPDF.write(sheets, new StreamByteSink_JavaDesktop(bytes));
      return bytes.toByteArray();
   }

}
