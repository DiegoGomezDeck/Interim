#include "doctest.h"

#include "NamedSnapshot.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "fakes/RunFolderFake.hpp"
#include "help/HelpPage.hpp"

#include <string>


static const std::string TWO = R"json({"name": "Two", "help": "Type `<Ftp>` & wait.", "machines": [{"label": "101", "drive0": null}, {"label": "102", "drive0": null}]})json";

static bool contains(const std::string& html, const std::string& part) {
  return html.find(part) != std::string::npos;
}

static std::string helpOf(const std::string& file) {
  RunFolderFake help;
  help.add("rooms/two.html", "<details data-include=\"disks\"></details>\n<ol><li data-machine=\"1\"><h3>Start</h3><code class=\"type\">Ftp</code></li></ol>");
  help.add("shared/disks.html", "<summary>Disks</summary>");
  return HelpPage(&help).of(RoomJSON::read(file, TWO), "rooms/" + file);
}

TEST_CASE("HelpPage is the help text of a room with its shared sections, each step with the label of its Alto and each command as a button") {
  const std::string html = helpOf("two.json");
  CHECK(contains(html, "<summary>Disks</summary>"));
  CHECK(contains(html, "<b class=\"machine\">102</b>"));
  CHECK(contains(html, "data-machine=\"1\" data-typed=\"Ftp&#13;\""));
}

TEST_CASE("HelpPage is a whole page in the look of the web's panel, which lets the panel behind show through") {
  const std::string html = helpOf("two.json");
  CHECK(html.find("<!DOCTYPE html>") == 0);
  CHECK(contains(html, "<link rel=\"stylesheet\" href=\"interim.css\">"));
  CHECK(contains(html, "background: transparent"));
  CHECK(contains(html, "class=\"helpPanelPart helpText\""));
}

TEST_CASE("HelpPage says to the host, as the message type, the machine and the text of the button pressed") {
  CHECK(contains(helpOf("two.json"), "window.webkit.messageHandlers.type.postMessage({ machine: Number(button.dataset.machine), typed: button.dataset.typed })"));
}

TEST_CASE("HelpPage of a room without a help text shows the help of its JSON, its commands in code") {
  CHECK(contains(helpOf("other.json"), "<p>Type <code>&lt;Ftp></code> &amp; wait.</p>"));
}

TEST_CASE("HelpPage of a room started from a snapshot shows the label and the help of the snapshot above the help of the room") {
  const RunFolderFake help;
  const NamedSnapshot snapshot("Ready & waiting", "snapshots/ready.snapshot", "Only `<Ftp>` is left.");
  const std::string   html = HelpPage(&help).of(RoomJSON::read("other.json", TWO), "rooms/other.json", snapshot);
  CHECK(html.find("<!DOCTYPE html>") == 0);
  CHECK(contains(html, "<h3>Ready &amp; waiting</h3><p>Only <code>&lt;Ftp></code> is left.</p><hr><p>Type <code>"));
}
