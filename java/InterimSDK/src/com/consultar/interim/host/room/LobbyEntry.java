package com.consultar.interim.host.room;

import com.consultar.interim.shared.NamedSnapshot;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.RunCommand;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class LobbyEntry {

   private static final String NO_COMMAND = "";

   private ArrayList<LobbyIcon> _filters;
   private String               _text;
   private ArrayList<String>    _commands;
   private ArrayList<String>    _commandTexts;

   private String commandWith(final String word) {
      for (int index = 0; index < _commands.size(); index++) {
         if (_commandTexts.get(index).indexOf(word) != -1) {
            return _commands.get(index);
         }
      }
      return LobbyEntry.NO_COMMAND;
   }

   public LobbyEntry(final Room room, final List<NamedSnapshot> ready) {
      _filters      = new ArrayList<>();
      _text         = SearchedText.folded(room.name() + "\n" + room.description());
      _commands     = new ArrayList<>();
      _commandTexts = new ArrayList<>();
      if (room.featured()) {
         _filters.add(LobbyIcon.highlights());
      }
      _filters.add(LobbyIcon.all());
      if (!room.entry().isEmpty()) {
         _filters.add(LobbyIcon.encyclopedia());
      }
      final List<LobbyIcon> icons = LobbyIcons.of(room, ready);
      _filters.addAll(icons);
      for (int machine = 0; machine < room.size(); machine++) {
         for (final RunCommand command : room.machine(machine).run().commands()) {
            _commands.add(command.label());
            _commandTexts.add(SearchedText.folded(command.label() + "\n" + command.text()));
         }
      }
   }

   public final boolean isIn(final String filter) {
      for (final LobbyIcon icon : _filters) {
         if (Objects.equals(icon.name(), filter)) {
            return true;
         }
      }
      return false;
   }

   public final boolean has(final SearchedText searched) {
      for (final String word : searched.wordsMissingIn(_text)) {
         if (Objects.equals(commandWith(word), LobbyEntry.NO_COMMAND)) {
            return false;
         }
      }
      return true;
   }

   public final String commandWith(final SearchedText searched) {
      final List<String> missing = searched.wordsMissingIn(_text);
      return missing.isEmpty() ? LobbyEntry.NO_COMMAND : commandWith(missing.get(0));
   }

   public void dispose() {
   }

}
