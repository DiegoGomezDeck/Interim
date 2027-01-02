#include "doctest.h"

#include "microassembler/mu/MuSource.hpp"
#include "platform/TemporaryFolder.hpp"

#include <stdexcept>
#include <string>
#include <vector>


static std::string statementsOf(const std::string& path) {
  const MuSource source(path);
  std::string    statements;
  for (const MuStatement& statement : source.statements()) {
    statements += statement.place() + "> " + statement.text() + "\n";
  }
  return statements;
}

static std::string statementsIn(const std::string& text) {
  const TemporaryFolder folder;
  return statementsOf(folder.write("main.mu", text));
}

static std::string refusalOf(const std::string& path) {
  try {
    MuSource source(path);
  }
  catch (const std::runtime_error& refusal) {
    return refusal.what();
  }
  return "read";
}

TEST_CASE("MuSource ends a statement at its semicolon, and takes the rest of the line as a comment") {
  CHECK(statementsIn("A: L_T; B: T_L;\n; only a comment\n\nTASK;\n") == "line 1> A:L_T\nline 4> TASK\n");
}

TEST_CASE("MuSource joins the lines of a statement, ignores blanks and control characters, and tells where the statement starts") {
  CHECK(statementsIn("\n$AND NOT T\t$5;\n!1,2,\n\t\x01" "A, B;\n") == "line 2> $ANDNOTT$5\nline 3> !1,2,A,B\n");
}

TEST_CASE("MuSource reads the lines of an Alto, which end in a carriage return, and ignores the formatting of Bravo up to it") {
  CHECK(statementsIn("TASK;\rBLOCK\x1a" "72j;b\r;\r\nNOP;") == "line 1> TASK\nline 2> BLOCK\nline 4> NOP\n");
}

TEST_CASE("MuSource puts the statements of an included file in the place of the include, with its name") {
  const TemporaryFolder folder;
  folder.write("Consts.mu", "$ONE$1;\n#More.mu;\n$TWO$2;\n");
  folder.write("More.mu", "\n$SIX$6;\n");
  CHECK(statementsOf(folder.write("main.mu", "TASK;\n# Consts.mu;\nBLOCK;\n")) ==
        "line 1> TASK\nConsts.mu, line 1> $ONE$1\nMore.mu, line 2> $SIX$6\nConsts.mu, line 3> $TWO$2\nline 3> BLOCK\n");
}

TEST_CASE("MuSource refuses a file that it cannot read, more than three levels of includes and a statement with no semicolon") {
  const TemporaryFolder folder;
  CHECK(refusalOf(folder.file("none.mu")) == "no microcode source " + folder.file("none.mu"));
  CHECK(refusalOf(folder.write("main.mu", "\n#None.mu;\n")) == "line 2: no microcode source " + folder.file("None.mu"));
  CHECK(refusalOf(folder.write("self.mu", "#self.mu;\n")) == "self.mu, line 1: an include inside three others");
  CHECK(refusalOf(folder.write("open.mu", "TASK;\nBLOCK\n")) == "line 2: a statement with no semicolon");
}
