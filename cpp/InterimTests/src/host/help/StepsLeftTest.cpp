#include "doctest.h"

#include "help/StepsLeft.hpp"

#include <string>


static const std::string HELP = "<p>Icons.</p>\n"
                                "<ol>\n"
                                "  <li data-skipped=\"empty full\">\n    <h3>Start</h3>\n    <code class=\"type\">init</code>\n  </li>\n"
                                "  <li data-skipped=\"full\">\n    <h3>Fill</h3>\n  </li>\n"
                                "  <li data-only=\"full\">\n    <h3>Look</h3>\n  </li>\n"
                                "  <li>\n    <h3>Evaluate</h3>\n  </li>\n"
                                "</ol>\n"
                                "<p>End.</p>";

static std::string leftFrom(const std::string& snapshotFile) {
  return StepsLeft(HELP, snapshotFile).fragment();
}

TEST_CASE("StepsLeft of a start from scratch are all but those written only for a snapshot, with no mark") {
  CHECK(leftFrom("") == "<p>Icons.</p>\n<ol>\n  <li>\n    <h3>Start</h3>\n    <code class=\"type\">init</code>\n  </li>\n  <li>\n    <h3>Fill</h3>\n  </li>\n  <li>\n    <h3>Evaluate</h3>\n  </li>\n</ol>\n<p>End.</p>");
}

TEST_CASE("StepsLeft of a snapshot are those it does not skip, and the others are folded under them, only to read") {
  CHECK(leftFrom("snapshots/empty.snapshot") == "<p>Icons.</p>\n<ol>\n  <li>\n    <h3>Fill</h3>\n  </li>\n  <li>\n    <h3>Evaluate</h3>\n  </li>\n</ol>\n"
                                                "<details class=\"skipped\"><summary>The other steps of the demo</summary>\n<ol>\n  <li>\n    <h3>Start</h3>\n    <code class=\"skipped\">init</code>\n  </li>\n</ol>\n</details>\n<p>End.</p>");
}

TEST_CASE("StepsLeft of a snapshot have the steps written only for it, in their place") {
  CHECK(leftFrom("snapshots/full.snapshot").find("<ol>\n  <li>\n    <h3>Look</h3>\n  </li>\n  <li>\n    <h3>Evaluate</h3>\n  </li>\n</ol>") != std::string::npos);
}

TEST_CASE("StepsLeft knows a snapshot by the name of its file, wherever it was opened from") {
  CHECK(leftFrom("empty") == leftFrom("snapshots/empty.snapshot"));
  CHECK(leftFrom("empty.snapshot") == leftFrom("snapshots/empty.snapshot"));
}

TEST_CASE("StepsLeft of a snapshot that the help does not know folds the help from scratch whole, as nobody knows what is done in it") {
  CHECK(leftFrom("mine.snapshot") == "<details class=\"skipped\"><summary>How to do it from scratch</summary>\n" + leftFrom("") + "\n</details>");
}

TEST_CASE("StepsLeft says no turn for a step that is folded, and keeps its Alto") {
  const std::string room = "<ol>\n  <li data-skipped=\"ready\" data-machine=\"1\" data-turn=\"Start it.\">\n  </li>\n  <li data-machine=\"0\" data-turn=\"Write.\">\n  </li>\n</ol>";
  CHECK(StepsLeft(room, "ready").fragment() == "<ol>\n  <li data-machine=\"0\" data-turn=\"Write.\">\n  </li>\n</ol>\n<details class=\"skipped\"><summary>The other steps of the demo</summary>\n<ol>\n  <li data-machine=\"1\">\n  </li>\n</ol>\n</details>");
}
