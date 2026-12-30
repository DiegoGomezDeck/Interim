package com.consultar.interim.host.room;

import com.consultar.interim.shared.RunTopic;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Objects;

public class LobbySelection {

   private ArrayList<LobbyEntry> _entries;
   private String                _chosen;
   private SearchedText          _searched;

   private static List<LobbyIcon> everyFilter() {
      ArrayList<LobbyIcon> every = new ArrayList<>(
            Arrays.asList(LobbyIcon.highlights(), LobbyIcon.all(), LobbyIcon.ready(), LobbyIcon.encyclopedia()));
      for (final RunTopic topic : RunTopic.all()) {
         every.add(LobbyIcon.of(topic));
      }
      every.add(LobbyIcon.sound());
      every.add(LobbyIcon.printer());
      return every;
   }

   private boolean hasEntriesIn(final String filter) {
      for (final LobbyEntry entry : _entries) {
         if (entry.isIn(filter)) {
            return true;
         }
      }
      return false;
   }

   private LobbyEntry entry(int index) {
      return _entries.get(SharedConversions.toIndex(index));
   }

   public LobbySelection(final List<LobbyEntry> entries) {
      _entries  = new ArrayList<>(entries);
      _chosen   = LobbyIcon.highlights().name();
      _searched = new SearchedText("");
      if (!hasEntriesIn(_chosen)) {
         _chosen = LobbyIcon.all().name();
      }
   }

   public final List<LobbyIcon> filters() {
      ArrayList<LobbyIcon> filters = new ArrayList<>();
      for (final LobbyIcon filter : LobbySelection.everyFilter()) {
         if (hasEntriesIn(filter.name())) {
            filters.add(filter);
         }
      }
      return filters;
   }

   public final String filter() {
      final boolean searchesBeyondTheHighlights = !_searched.isEmpty() && Objects.equals(_chosen, LobbyIcon.highlights().name());
      return searchesBeyondTheHighlights ? LobbyIcon.all().name() : _chosen;
   }

   public final void choose(final String filter) {
      _chosen = filter;
      if (Objects.equals(_chosen, LobbyIcon.highlights().name())) {
         search("");
      }
   }

   public final String text() {
      return _searched.text();
   }

   public final void search(final String text) {
      _searched = new SearchedText(text);
   }

   public final boolean shows(int index) {
      return entry(index).isIn(filter()) && entry(index).has(_searched);
   }

   public final String commandFoundIn(int index) {
      return entry(index).commandWith(_searched);
   }

   public void dispose() {
   }

}
