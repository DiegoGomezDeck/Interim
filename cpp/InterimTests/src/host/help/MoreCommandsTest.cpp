#include "doctest.h"

#include "RunCommand.hpp"
#include "help/HelpHTML.hpp"
#include "help/MoreCommands.hpp"

#include <string>
#include <vector>


static const std::vector<RunCommand> COMMANDS = { RunCommand("Mail", "Laurel"), RunCommand("Compare", "a<b>c") };

TEST_CASE("MoreCommands lists with a button each command of an Alto that no step of its help types") {
  const std::string html = MoreCommands(COMMANDS, 2).missingIn("<button type=\"button\" class=\"type\" data-machine=\"2\" data-typed=\"Laurel&#13;\">Type <code>Laurel</code></button>");
  CHECK(html == "<h3>More commands</h3>\n<ul class=\"moreCommands\">\n<li><span>Compare</span> <button type=\"button\" class=\"type\" data-machine=\"2\" data-typed=\"a&lt;b>c&#13;\">Type <code>a&lt;b>c</code></button></li>\n</ul>");
}

TEST_CASE("MoreCommands says nothing when the steps type them all, however they write the angle brackets") {
  CHECK(MoreCommands(COMMANDS, 0).missingIn(HelpHTML("<code class=\"type\">Laurel</code><code class=\"type\">a&lt;b&gt;c</code>", {}).text()).empty());
}

TEST_CASE("MoreCommands takes no notice of what another Alto types") {
  CHECK(MoreCommands({ RunCommand("Mail", "Laurel") }, 1).missingIn("<button type=\"button\" class=\"type\" data-machine=\"0\" data-typed=\"Laurel&#13;\">Type <code>Laurel</code></button>").find("Laurel") != std::string::npos);
}

TEST_CASE("MoreCommands does not offer the command of a step that the snapshot skips") {
  CHECK(MoreCommands({ RunCommand("Compare", "a<b>c") }, 0).missingIn("<code class=\"skipped\">a&lt;b&gt;c</code>").empty());
}
