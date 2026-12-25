package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class RunCatalogue {

   private static final String RUN_FILE_SUFFIX = ".json";
   private static final String LAUNCHER_INDEX  = "index.json";

   private ArrayList<Run>    _runs;
   private ArrayList<Room>   _rooms;
   private ArrayList<String> _problems;

   private static Room roomOf(final Run run, final String text) {
      return new Room(run).withSnapshots(NamedSnapshotsJSON.read(RunJSON.nameOf(run.file()), new FlatJSONObject(text)));
   }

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
         final String text = folder.text(fileName);
         final Run    run  = RunJSON.read(fileName, text);
         _rooms.add(RunCatalogue.roomOf(run, text));
         _runs.add(new Run(run));
      }
      catch (final RuntimeException unreadable) {
         _problems.add(unreadable.getMessage());
      }
   }

   public RunCatalogue(RunFolder folder) {
      _runs     = new ArrayList<>();
      _rooms    = new ArrayList<>();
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

   public final Room room(int index) {
      return _rooms.get(SharedConversions.toIndex(index));
   }

   public final List<String> problems() {
      return _problems;
   }

   public void dispose() {
   }

}
