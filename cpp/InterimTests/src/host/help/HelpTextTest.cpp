#include "doctest.h"

#include "help/HelpText.hpp"

#include <map>
#include <string>
#include <vector>


static const std::vector<std::string> ONE_ALTO  = { "Alto II XM" };
static const std::vector<std::string> TWO_ALTOS = { "101 Alan: FTP", "102 Adele: FTP" };

TEST_CASE("HelpText leaves a text with no step and no command as it is") {
  CHECK(HelpText("<p>Press <kbd>Esc</kbd>.</p>").html(TWO_ALTOS) == "<p>Press <kbd>Esc</kbd>.</p>");
}

TEST_CASE("HelpText puts the name of the Alto of a step, its label in the room, before the step's title") {
  CHECK(HelpText("<li data-machine=\"1\">\n<h3>Start FTP</h3></li>").html(TWO_ALTOS) == "<li data-machine=\"1\">\n<h3><b class=\"machine\">102 Adele: FTP</b> Start FTP</h3></li>");
}

TEST_CASE("HelpText escapes the name of the Alto, which is plain text in the room") {
  CHECK(HelpText("<li data-machine=\"0\"><h3>Go</h3></li>").html({ "A & <B>", "C" }) == "<li data-machine=\"0\"><h3><b class=\"machine\">A &amp; &lt;B></b> Go</h3></li>");
}

TEST_CASE("HelpText names no Alto before a title that is not of a step, nor before any in a room of one") {
  CHECK(HelpText("<h3>Games</h3>").html(TWO_ALTOS) == "<h3>Games</h3>");
  CHECK(HelpText("<li data-machine=\"0\"><h3>Go</h3></li>").html(ONE_ALTO) == "<li data-machine=\"0\"><h3>Go</h3></li>");
}

TEST_CASE("HelpText names no Alto for a step of a machine the room does not have") {
  CHECK(HelpText("<li data-machine=\"2\"><h3>Go</h3></li>").html(TWO_ALTOS) == "<li data-machine=\"2\"><h3>Go</h3></li>");
}

TEST_CASE("HelpText makes each command to type a button that says the machine of its step, the first with no step, and what it types, RETURN included") {
  CHECK(HelpText("<code class=\"type\">Ftp</code>").html(TWO_ALTOS) == "<button type=\"button\" class=\"type\" data-machine=\"0\" data-typed=\"Ftp&#13;\">Type <code>Ftp</code></button>");
  CHECK(HelpText("<li data-machine=\"1\"><code class=\"type\">Ftp</code></li>").html(TWO_ALTOS) == "<li data-machine=\"1\"><button type=\"button\" class=\"type\" data-machine=\"1\" data-typed=\"Ftp&#13;\">Type <code>Ftp</code></button></li>");
}

TEST_CASE("HelpText keeps the characters of a command that HTML writes as entities, and its quotes, in what the button types") {
  CHECK(HelpText("<code class=\"type\">\"joe _ a &lt; b</code>").html(ONE_ALTO) == "<button type=\"button\" class=\"type\" data-machine=\"0\" data-typed=\"&quot;joe _ a &lt; b&#13;\">Type <code>\"joe _ a &lt; b</code></button>");
}

TEST_CASE("HelpText's button types what the command of the run would: no RETURN after a backquote, the LF that runs a line of Smalltalk-72") {
  CHECK(HelpText("<code class=\"type\">init`</code>").html(ONE_ALTO) == "<button type=\"button\" class=\"type\" data-machine=\"0\" data-typed=\"init`\">Type <code>init`</code></button>");
}

TEST_CASE("HelpText leaves a code that is not to type as it is") {
  CHECK(HelpText("<code>Hello.bravo</code>").html(ONE_ALTO) == "<code>Hello.bravo</code>");
}

TEST_CASE("HelpText says which shared sections it includes, each once, in their order") {
  CHECK(HelpText("<p>Nothing</p>").sections().empty());
  CHECK(HelpText("<details data-include=\"mouse\"></details><figure data-include=\"st76-pane\"></figure><details data-include=\"mouse\"></details>").sections() == std::vector<std::string>{ "mouse", "st76-pane" });
}

TEST_CASE("HelpText with the shared sections has each inside the element that includes it") {
  const std::map<std::string, std::string> sections = { { "mouse", "<summary>The mouse</summary>" }, { "st76-pane", "<svg/>" } };
  const HelpText                           text("<details data-include=\"mouse\"></details><figure data-include=\"st76-pane\"></figure>");
  CHECK(text.with(sections).html(ONE_ALTO) == "<details><summary>The mouse</summary></details><figure><svg/></figure>");
}

TEST_CASE("HelpText with the shared sections has the commands of a section as buttons too") {
  CHECK(HelpText("<details data-include=\"executive\"></details>").with({ { "executive", "<code class=\"type\">?</code>" } }).html(ONE_ALTO) == "<details><button type=\"button\" class=\"type\" data-machine=\"0\" data-typed=\"?&#13;\">Type <code>?</code></button></details>");
}

TEST_CASE("HelpText leaves an include whose section is not there empty") {
  CHECK(HelpText("<details data-include=\"mouse\"></details>").with({}).html(ONE_ALTO) == "<details data-include=\"mouse\"></details>");
}

TEST_CASE("HelpText of a snapshot has only the steps left in it, and one of no snapshot is as it was") {
  const HelpText text("<ol>\n  <li data-skipped=\"ready\">\n  </li>\n  <li>\n  </li>\n</ol>");
  CHECK(text.startedFrom("ready").html(ONE_ALTO).find("<ol>\n  <li>\n  </li>\n</ol>") == 0);
  CHECK(text.startedFrom("").html(ONE_ALTO) == "<ol>\n  <li>\n  </li>\n  <li>\n  </li>\n</ol>");
}

static const std::string DESCRIBED = "<section class=\"description\">\n<p>A game.</p>\n<details data-include=\"history\"></details>\n</section>\n<ol>\n  <li>\n  </li>\n</ol>";

TEST_CASE("HelpText tells its description, which says what the demo is, apart from the help, which says how to use it") {
  CHECK(HelpText(DESCRIBED).description().html(ONE_ALTO) == "<p>A game.</p>\n<details data-include=\"history\"></details>\n");
  CHECK(HelpText(DESCRIBED).withoutDescription().html(ONE_ALTO) == "<ol>\n  <li>\n  </li>\n</ol>");
}

TEST_CASE("HelpText with no description is all help") {
  CHECK(HelpText("<p>Press <kbd>Esc</kbd>.</p>").description().html(ONE_ALTO).empty());
  CHECK(HelpText("<p>Press <kbd>Esc</kbd>.</p>").withoutDescription().html(ONE_ALTO) == "<p>Press <kbd>Esc</kbd>.</p>");
}
