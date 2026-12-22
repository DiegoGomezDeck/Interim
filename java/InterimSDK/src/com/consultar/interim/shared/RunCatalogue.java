package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class RunCatalogue {

   private static final String RUN_FILE_SUFFIX = ".json";
   private static final String LAUNCHER_INDEX  = "index.json";

   private ArrayList<Run>    _runs;
   private ArrayList<String> _problems;

   private static boolean isRunFile(final String fileName) {
      final boolean endsAsRun = fileName.length() > RunCatalogue.RUN_FILE_SUFFIX.length()
            && fileName.startsWith(RunCatalogue.RUN_FILE_SUFFIX, fileName.length() - RunCatalogue.RUN_FILE_SUFFIX.length());
      return endsAsRun && fileName.charAt(0) != '.' && !Objects.equals(fileName, RunCatalogue.LAUNCHER_INDEX);
   }

   private void addAll(RunFolder folder, final List<String> fileNames) {
      for (int index = 0; index < SharedConversions.toInt(fileNames.size()); index++) {
         add(folder, fileNames.get(SharedConversions.toIndex(index)));
      }
   }

   private void add(RunFolder folder, final String fileName) {
      try {
         _runs.add(RunJSON.read(fileName, folder.text(fileName)));
      }
      catch (final RuntimeException unreadable) {
         _problems.add(unreadable.getMessage());
      }
   }

   private int indexOfFile(final String file) {
      int index = 0;
      while (index < size() && !Objects.equals(run(index).file(), file)) {
         index++;
      }
      return index;
   }

   public RunCatalogue(RunFolder folder) {
      _runs     = new ArrayList<>();
      _problems = new ArrayList<>();
      try {
         addAll(folder, RunCatalogue.catalogueFiles(folder));
      }
      catch (final RuntimeException unlisted) {
         _problems.add(unlisted.getMessage());
      }
   }

   public static List<String> catalogueFiles(RunFolder folder) {
      final List<String> fileNames = folder.fileNames();
      ArrayList<String>  runs      = new ArrayList<>();
      for (int index = 0; index < SharedConversions.toInt(fileNames.size()); index++) {
         final String fileName = fileNames.get(SharedConversions.toIndex(index));
         if (RunCatalogue.isRunFile(fileName)) {
            runs.add(fileName);
         }
      }
      runs.sort(java.util.Comparator.comparing((final String fileName) -> fileName.getBytes(java.nio.charset.StandardCharsets.UTF_8),
                                               java.util.Arrays::compareUnsigned));
      return runs;
   }

   public final int size() {
      return SharedConversions.toInt(_runs.size());
   }

   public final Run run(int index) {
      return _runs.get(SharedConversions.toIndex(index));
   }

   public final boolean hasFile(final String file) {
      return indexOfFile(file) < size();
   }

   public final Run runOfFile(final String file) {
      return run(indexOfFile(file));
   }

   public final List<String> problems() {
      return _problems;
   }

   public void dispose() {
   }

}
