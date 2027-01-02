package com.consultar.interim.host.help;

import com.consultar.interim.host.credits.Origin;
import com.consultar.interim.host.credits.Origins;
import com.consultar.interim.host.panels.MarkedRun;
import com.consultar.interim.host.panels.MarkedText;
import com.consultar.interim.host.room.RoomText;
import com.consultar.interim.shared.NamedSnapshot;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.RunFolder;
import com.consultar.interim.shared.SharedConversions;
import com.consultar.interim.shared.TextPrefix;
import java.util.ArrayList;
import java.util.List;
import java.util.TreeMap;

public class HelpPage {

   private static final String HEAD              = "<!DOCTYPE html>\n<html class=\"ios\">\n<head>\n<meta charset=\"utf-8\">\n<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n<link rel=\"stylesheet\" href=\"interim.css\">\n<style>html, body { background: transparent; }</style>\n</head>\n<body class=\"helpPanelPart helpText\">\n";
   private static final String TAIL              = "\n<script src=\"pressed-buttons.js\"></script>\n<script>\ndocument.addEventListener(\"click\", function(event) {\n  var button = event.target.closest(\"button.type\");\n  var turn   = event.target.closest(\"button.turn\");\n  var link   = event.target.closest(\"a.demo\");\n  var door   = event.target.closest(\"a.door\");\n  var entry  = event.target.closest(\"a.entry\");\n  var site   = event.target.closest(\"a[href^='https:']\");\n  if (button !== null) {\n    window.webkit.messageHandlers.type.postMessage({ machine: Number(button.dataset.machine), typed: button.dataset.typed });\n  }\n  if (turn !== null) {\n    window.webkit.messageHandlers.turn.postMessage(Number(turn.dataset.turn));\n  }\n  if (link !== null) {\n    event.preventDefault();\n    window.webkit.messageHandlers.open.postMessage(new URLSearchParams(link.search).get(\"room\"));\n  }\n  if (door !== null) {\n    event.preventDefault();\n    window.webkit.messageHandlers.enter.postMessage(door.getAttribute(\"href\"));\n  }\n  if (entry !== null) {\n    event.preventDefault();\n    window.webkit.messageHandlers.read.postMessage(new URLSearchParams(entry.search).get(\"entry\") || \"\");\n  }\n  if (site !== null) {\n    event.preventDefault();\n    window.webkit.messageHandlers.browse.postMessage(site.href);\n  }\n});\n</script>\n</body>\n</html>\n";
   private static final String ENCYCLOPEDIA_HEAD = "<!DOCTYPE html>\n<html class=\"ios\" lang=\"en\">\n<head>\n<meta charset=\"utf-8\">\n<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n<link rel=\"stylesheet\" href=\"encyclopedia.css\">\n</head>\n<body>\n<main class=\"encyclopedia\">\n";
   private static final String ENCYCLOPEDIA_TAIL = "</main>" + HelpPage.TAIL;
   private static final String USING_INTERIM     = "using-interim";
   private static final String ABOUT             = "about";
   private static final String ABOUT_INTERIM     = "about-interim";
   private static final String ENCYCLOPEDIA      = "encyclopedia";
   private static final String TEXT_EXTENSION    = ".html";

   private final RunFolder _help;
   private final String    _snapshotFile;

   private String fragmentOf(final Room room, final String demo) {
      try {
         final HelpTurns turns = turnsOf(room, demo);
         return turns.room() + (room.size() == 1 ? HelpPage.missingCommandsOf(room, 0, turns.whole()) : "");
      }
      catch (final IllegalStateException ignored1) {
         return HelpPage.helpOfItsJSON(room);
      }
   }

   private String descriptionIn(final String demo) {
      try {
         return wholeTextOf(fileOf(demo)).description().html(new ArrayList<>());
      }
      catch (final IllegalStateException ignored1) {
         return "";
      }
   }

   private String fileOf(final String demo) {
      return _help.text(TextPrefix.upTo(demo, demo.lastIndexOf('.')) + HelpPage.TEXT_EXTENSION);
   }

   private String pageOf(final String name) {
      return HelpPage.HEAD + withItsSections(_help.text(name + HelpPage.TEXT_EXTENSION)) + HelpPage.TAIL;
   }

   private static String missingCommandsOf(final Room room, int machine, final String told) {
      return new MoreCommands(room.machine(machine).run().commands(), SharedConversions.toIndex(machine)).missingIn(told);
   }

   private String withItsSections(final String fragment) {
      return wholeTextOf(fragment).html(new ArrayList<>());
   }

   private HelpText wholeTextOf(final String fragment) {
      final HelpText          text     = new HelpText(fragment);
      TreeMap<String, String> sections = new TreeMap<>();
      for (final String name : text.sections()) {
         sections.put(name, _help.text("shared/" + name + HelpPage.TEXT_EXTENSION));
      }
      return text.with(sections);
   }

   private static String helpOfItsJSON(final Room room) {
      return HelpPage.paragraphOf(RoomText.help(room));
   }

   private static String helpOf(final NamedSnapshot snapshot) {
      return "<h3>" + HelpHTML.escaped(snapshot.label()) + "</h3>" + HelpPage.paragraphOf(snapshot.help());
   }

   private static String paragraphOf(final SnapshotNotes notes) {
      return notes.isEmpty() ? "" : "<p class=\"snapshotNotes\">" + HelpHTML.escaped(notes.text()) + "</p>";
   }

   private static String paragraphOf(final String marked) {
      String html = "<p>";
      for (final MarkedRun run : MarkedText.runsOf(marked)) {
         final String text = HelpHTML.escaped(run.text());
         html += run.isCode() ? "<code>" + text + "</code>" : text;
      }
      return html + "</p>";
   }

   private static String originsOf(final Room room) {
      String items = "";
      for (final Origin origin : Origins.of(room)) {
         items += HelpPage.itemOf(origin);
      }
      return items.isEmpty() ? "" : "<details><summary>Packs and PROMs</summary><ul class=\"origins\">" + items + "</ul></details>";
   }

   private static String itemOf(final Origin origin) {
      return "<li><div class=\"name\">" + HelpHTML.escaped(origin.name()) + "</div><a class=\"site\" href=\"" + HelpHTML.escaped(origin.link())
            + "\">" + HelpHTML.escaped(origin.site()) + "</a><div class=\"account\">" + HelpHTML.escaped(origin.account()) + "</div></li>";
   }

   private static List<String> labelsOf(final Room room) {
      ArrayList<String> labels = new ArrayList<>();
      for (int machine = 0; machine < room.size(); machine++) {
         labels.add(room.machine(machine).label());
      }
      return labels;
   }

   public HelpPage(RunFolder help) {
      this(help, "");
   }

   public HelpPage(RunFolder help, final String snapshotFile) {
      _help         = help;
      _snapshotFile = snapshotFile;
   }

   public final String of(final Room room, final String demo) {
      return HelpPage.HEAD + fragmentOf(room, demo) + HelpPage.TAIL;
   }

   public final String of(final Room room, final String demo, final NamedSnapshot snapshot, final SnapshotNotes notes) {
      return HelpPage.HEAD + HelpPage.helpOf(snapshot) + HelpPage.paragraphOf(notes) + "<hr>" + fragmentOf(room, demo) + HelpPage.TAIL;
   }

   public final String descriptionOf(final Room room, final String demo) {
      return HelpPage.HEAD + HelpPage.paragraphOf(room.description()) + descriptionIn(demo) + "<p>" + HelpHTML.escaped(room.background().credit())
            + "</p>" + HelpPage.originsOf(room) + HelpPage.TAIL;
   }

   public final HelpTurns turnsOf(final Room room, final String demo) {
      return wholeTextOf(fileOf(demo)).withoutDescription().startedFrom(_snapshotFile).turns(HelpPage.labelsOf(room));
   }

   public final String stepsOf(final Room room, final String demo, int turn) {
      return HelpPage.HEAD + turnsOf(room, demo).stepsOf(turn) + HelpPage.TAIL;
   }

   public final String moreCommandsOf(final Room room, final String demo, int machine) {
      return HelpPage.HEAD + HelpPage.missingCommandsOf(room, machine, turnsOf(room, demo).inTheCards()) + HelpPage.TAIL;
   }

   public final String usingInterim() {
      return pageOf(HelpPage.USING_INTERIM);
   }

   public final String aboutInterim() {
      return pageOf(HelpPage.ABOUT_INTERIM);
   }

   public final String about() {
      return HelpPage.ENCYCLOPEDIA_HEAD + _help.text(HelpPage.ABOUT + HelpPage.TEXT_EXTENSION) + HelpPage.ENCYCLOPEDIA_TAIL;
   }

   public final String encyclopedia() {
      return HelpPage.ENCYCLOPEDIA_HEAD + _help.text(HelpPage.ENCYCLOPEDIA + HelpPage.TEXT_EXTENSION) + HelpPage.ENCYCLOPEDIA_TAIL;
   }

   public final String entry(final String name) {
      try {
         return HelpPage.ENCYCLOPEDIA_HEAD + _help.text(HelpPage.ENCYCLOPEDIA + "/" + name + HelpPage.TEXT_EXTENSION) + HelpPage.ENCYCLOPEDIA_TAIL;
      }
      catch (final IllegalStateException ignored1) {
         return encyclopedia();
      }
   }

   public void dispose() {
   }

}
