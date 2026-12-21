package com.consultar.interim.shared;

import java.util.List;

public interface RunFolder {

   void dispose();

   List<String> fileNames();

   String text(final String fileName);

}
