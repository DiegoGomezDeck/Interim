package com.consultar.interim.host.help;

import java.util.stream.IntStream;

public class SnapshotNotes {

   private String _description;
   private String _author;

   private static String trimmed(final String text) {
      final int first = IntStream.range(0, text.length())
            .filter((position) -> GlobalMembersSnapshotNotes.BLANKS.indexOf(text.charAt(position)) < 0)
            .findFirst()
            .orElse(-1);
      if (first == -1) {
         return "";
      }
      int end = text.length();
      while (GlobalMembersSnapshotNotes.BLANKS.indexOf(text.charAt(end - 1)) != -1) {
         end--;
      }
      return text.substring(first, first + (end - first));
   }

   public SnapshotNotes() {
      this("", "");
   }

   public SnapshotNotes(final String description, final String author) {
      _description = SnapshotNotes.trimmed(description);
      _author      = SnapshotNotes.trimmed(author);
   }

   public final String description() {
      return _description;
   }

   @Override
   public String toString() {
      return description();
   }

   public final String author() {
      return _author;
   }

   public final boolean isEmpty() {
      return _description.isEmpty() && _author.isEmpty();
   }

   public final String text() {
      if (_author.isEmpty()) {
         return _description;
      }
      return _description + (_description.isEmpty() ? "" : "\n") + GlobalMembersSnapshotNotes.BY + _author;
   }

   public void dispose() {
   }

}
