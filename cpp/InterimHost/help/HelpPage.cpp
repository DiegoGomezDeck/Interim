#include "help/HelpPage.hpp"

#include "SharedConversions.hpp"
#include "TextPrefix.hpp"
#include "credits/Origins.hpp"
#include "help/HelpHTML.hpp"
#include "help/MoreCommands.hpp"
#include "panels/MarkedText.hpp"
#include "room/RoomText.hpp"

#include <map>
#include <stdexcept>


const std::string HelpPage::HEAD = R"html(<!DOCTYPE html>
<html class="ios">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<link rel="stylesheet" href="interim.css">
<style>html, body { background: transparent; }</style>
</head>
<body class="helpPanelPart helpText">
)html";
const std::string HelpPage::ENCYCLOPEDIA_HEAD = R"html(<!DOCTYPE html>
<html class="ios" lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<link rel="stylesheet" href="encyclopedia.css">
</head>
<body>
<main class="encyclopedia">
)html";
const std::string HelpPage::TAIL = R"html(
<script src="pressed-buttons.js"></script>
<script>
document.addEventListener("click", function(event) {
  var button = event.target.closest("button.type");
  var turn   = event.target.closest("button.turn");
  var link   = event.target.closest("a.demo");
  var door   = event.target.closest("a.door");
  var entry  = event.target.closest("a.entry");
  var site   = event.target.closest("a[href^='https:']");
  if (button !== null) {
    window.webkit.messageHandlers.type.postMessage({ machine: Number(button.dataset.machine), typed: button.dataset.typed });
  }
  if (turn !== null) {
    window.webkit.messageHandlers.turn.postMessage(Number(turn.dataset.turn));
  }
  if (link !== null) {
    event.preventDefault();
    window.webkit.messageHandlers.open.postMessage(new URLSearchParams(link.search).get("room"));
  }
  if (door !== null) {
    event.preventDefault();
    window.webkit.messageHandlers.enter.postMessage(door.getAttribute("href"));
  }
  if (entry !== null) {
    event.preventDefault();
    window.webkit.messageHandlers.read.postMessage(new URLSearchParams(entry.search).get("entry") || "");
  }
  if (site !== null) {
    event.preventDefault();
    window.webkit.messageHandlers.browse.postMessage(site.href);
  }
});
</script>
</body>
</html>
)html";
const std::string HelpPage::ENCYCLOPEDIA_TAIL = "</main>" + TAIL;
const std::string HelpPage::USING_INTERIM  = "using-interim";
const std::string HelpPage::ABOUT          = "about";
const std::string HelpPage::ABOUT_INTERIM  = "about-interim";
const std::string HelpPage::ENCYCLOPEDIA   = "encyclopedia";
const std::string HelpPage::TEXT_EXTENSION = ".html";

HelpPage::HelpPage(const RunFolder* help) :
  HelpPage(help, "")
{
}

HelpPage::HelpPage(const RunFolder* help, const std::string& snapshotFile) :
  _help(help),
  _snapshotFile(snapshotFile)
{
}

std::string HelpPage::of(const Room& room, const std::string& demo) const {
  return HEAD + fragmentOf(room, demo) + TAIL;
}

std::string HelpPage::of(const Room& room, const std::string& demo, const NamedSnapshot& snapshot, const SnapshotNotes& notes) const {
  return HEAD + helpOf(snapshot) + paragraphOf(notes) + "<hr>" + fragmentOf(room, demo) + TAIL;
}

std::string HelpPage::descriptionOf(const Room& room, const std::string& demo) const {
  return HEAD + paragraphOf(room.description()) + descriptionIn(demo) + "<p>" + HelpHTML::escaped(room.background().credit()) + "</p>" + originsOf(room) + TAIL;
}

std::string HelpPage::descriptionIn(const std::string& demo) const {
  try {
    return wholeTextOf(fileOf(demo)).description().html({});
  }
  catch (const std::runtime_error&) {
    return "";
  }
}

std::string HelpPage::fileOf(const std::string& demo) const {
  return _help->text(TextPrefix::upTo(demo, demo.rfind('.')) + TEXT_EXTENSION);
}

std::string HelpPage::originsOf(const Room& room) {
  std::string items = "";
  for (const Origin& origin : Origins::of(room)) {
    items += itemOf(origin);
  }
  return items.empty() ? "" : "<details><summary>Packs and PROMs</summary><ul class=\"origins\">" + items + "</ul></details>";
}

std::string HelpPage::itemOf(const Origin& origin) {
  return "<li><div class=\"name\">" + HelpHTML::escaped(origin.name()) + "</div><a class=\"site\" href=\"" + HelpHTML::escaped(origin.link()) + "\">" + HelpHTML::escaped(origin.site()) + "</a><div class=\"account\">" + HelpHTML::escaped(origin.account()) + "</div></li>";
}

std::string HelpPage::usingInterim() const {
  return pageOf(USING_INTERIM);
}

std::string HelpPage::aboutInterim() const {
  return pageOf(ABOUT_INTERIM);
}

std::string HelpPage::pageOf(const std::string& name) const {
  return HEAD + withItsSections(_help->text(name + TEXT_EXTENSION)) + TAIL;
}

std::string HelpPage::about() const {
  return ENCYCLOPEDIA_HEAD + _help->text(ABOUT + TEXT_EXTENSION) + ENCYCLOPEDIA_TAIL;
}

std::string HelpPage::encyclopedia() const {
  return ENCYCLOPEDIA_HEAD + _help->text(ENCYCLOPEDIA + TEXT_EXTENSION) + ENCYCLOPEDIA_TAIL;
}

std::string HelpPage::entry(const std::string& name) const {
  try {
    return ENCYCLOPEDIA_HEAD + _help->text(ENCYCLOPEDIA + "/" + name + TEXT_EXTENSION) + ENCYCLOPEDIA_TAIL;
  }
  catch (const std::runtime_error&) {
    return encyclopedia();
  }
}

std::string HelpPage::fragmentOf(const Room& room, const std::string& demo) const {
  try {
    const HelpTurns turns = turnsOf(room, demo);
    return turns.room() + (room.size() == 1 ? missingCommandsOf(room, 0, turns.whole()) : "");
  }
  catch (const std::runtime_error&) {
    return helpOfItsJSON(room);
  }
}

HelpTurns HelpPage::turnsOf(const Room& room, const std::string& demo) const {
  return wholeTextOf(fileOf(demo)).withoutDescription().startedFrom(_snapshotFile).turns(labelsOf(room));
}

std::string HelpPage::stepsOf(const Room& room, const std::string& demo, int turn) const {
  return HEAD + turnsOf(room, demo).stepsOf(turn) + TAIL;
}

std::string HelpPage::moreCommandsOf(const Room& room, const std::string& demo, int machine) const {
  return HEAD + missingCommandsOf(room, machine, turnsOf(room, demo).inTheCards()) + TAIL;
}

std::string HelpPage::missingCommandsOf(const Room& room, int machine, const std::string& told) {
  return MoreCommands(room.machine(machine).run().commands(), SharedConversions::toIndex(machine)).missingIn(told);
}

std::string HelpPage::withItsSections(const std::string& fragment) const {
  return wholeTextOf(fragment).html({});
}

HelpText HelpPage::wholeTextOf(const std::string& fragment) const {
  const HelpText                     text(fragment);
  std::map<std::string, std::string> sections;
  for (const std::string& name : text.sections()) {
    sections[name] = _help->text("shared/" + name + TEXT_EXTENSION);
  }
  return text.with(sections);
}

std::string HelpPage::helpOfItsJSON(const Room& room) {
  return paragraphOf(RoomText::help(room));
}

std::string HelpPage::helpOf(const NamedSnapshot& snapshot) {
  return "<h3>" + HelpHTML::escaped(snapshot.label()) + "</h3>" + paragraphOf(snapshot.help());
}

std::string HelpPage::paragraphOf(const SnapshotNotes& notes) {
  return notes.isEmpty() ? "" : "<p class=\"snapshotNotes\">" + HelpHTML::escaped(notes.text()) + "</p>";
}

std::string HelpPage::paragraphOf(const std::string& marked) {
  std::string html = "<p>";
  for (const MarkedRun& run : MarkedText::runsOf(marked)) {
    const std::string text = HelpHTML::escaped(run.text());
    html += run.isCode() ? "<code>" + text + "</code>" : text;
  }
  return html + "</p>";
}

std::vector<std::string> HelpPage::labelsOf(const Room& room) {
  std::vector<std::string> labels;
  for (int machine = 0; machine < room.size(); machine++) {
    labels.push_back(room.machine(machine).label());
  }
  return labels;
}
