package com.consultar.interim.host.room;

import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class SearchedText {

   private String            _text;
   private ArrayList<String> _words;

   private static boolean isCapital(char character) {
      return character >= 'A' && character <= 'Z';
   }

   private static List<String> wordsOf(final String text) {
      ArrayList<String> words = new ArrayList<>();
      String            word  = "";
      for (int index = 0; index < text.length(); index++) {
         if (GlobalMembersSearchedText.BLANKS.indexOf(text.charAt(index)) == -1) {
            word += text.charAt(index);
         }
         else {
            SearchedText.add(words, word);
            word = "";
         }
      }
      SearchedText.add(words, word);
      return words;
   }

   private static void add(List<String> words, final String word) {
      if (!word.isEmpty()) {
         words.add(SearchedText.folded(word));
      }
   }

   public SearchedText(final String text) {
      _text  = text;
      _words = new ArrayList<>(SearchedText.wordsOf(text));
   }

   public static String folded(final String text) {
      String folded = "";
      for (int index = 0; index < text.length(); index++) {
         folded += SearchedText.isCapital(text.charAt(index)) ? SharedConversions.charOf(text.charAt(index) - 'A' + 'a') : text.charAt(index);
      }
      return folded;
   }

   public final String text() {
      return _text;
   }

   public final boolean isEmpty() {
      return _words.isEmpty();
   }

   public final List<String> wordsMissingIn(final String folded) {
      ArrayList<String> missing = new ArrayList<>();
      for (final String word : _words) {
         if (folded.indexOf(word) == -1) {
            missing.add(word);
         }
      }
      return missing;
   }

   public void dispose() {
   }

}
