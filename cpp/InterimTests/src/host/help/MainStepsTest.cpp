#include "doctest.h"

#include "help/MainSteps.hpp"


TEST_CASE("MainSteps are the first numbered steps of a help, with the lists inside them, and not the ones after") {
  CHECK(MainSteps("<p>Look.</p>\n<ol>\n  <li>\n    <ol>\n      <li>a</li>\n    </ol>\n  </li>\n</ol>\n<p>Or Bravo:</p>\n<ol>\n  <li>b</li>\n</ol>").html()
        == "<ol>\n  <li>\n    <ol>\n      <li>a</li>\n    </ol>\n  </li>\n</ol>");
}

TEST_CASE("MainSteps are none when the help has no steps, or only folded ones") {
  CHECK(MainSteps("<p>Look.</p>").html() == "");
  CHECK(MainSteps("<details class=\"skipped\"><summary>From scratch</summary>\n<details><p>Disks</p></details>\n<ol>\n  <li>a</li>\n</ol>\n</details>").html() == "");
}

TEST_CASE("MainSteps come after what the help folds before them") {
  CHECK(MainSteps("<details><summary>Disks</summary><ol>\n  <li>a</li>\n</ol></details>\n<ol>\n  <li>b</li>\n</ol>").html() == "<ol>\n  <li>b</li>\n</ol>");
}
