#include "doctest.h"

#include "MonospaceConsoleText.hpp"


TEST_CASE("MonospaceConsoleText formats a text for one console.log, styled by its %c directive") {
  CHECK(MonospaceConsoleText::format(" __\n|  |\n") == "%c __\n|  |\n");
}

TEST_CASE("MonospaceConsoleText keeps the text's % signs out of console.log's directives") {
  CHECK(MonospaceConsoleText::format("100% %s") == "%c100%% %%s");
}

TEST_CASE("MonospaceConsoleText's style keeps the text's columns and spaces") {
  CHECK(MonospaceConsoleText::STYLE == "font-family: monospace; white-space: pre");
}
