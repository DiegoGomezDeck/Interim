#include "doctest.h"

#include "help/TextScanner.hpp"


TEST_CASE("TextScanner is at its end once it has given every character") {
  TextScanner scanner("ab");
  CHECK_FALSE(scanner.atEnd());
  CHECK(scanner.next() == "a");
  CHECK(scanner.next() == "b");
  CHECK(scanner.atEnd());
}

TEST_CASE("TextScanner skips what is next only if it is what is expected") {
  TextScanner scanner("<li>Go");
  CHECK_FALSE(scanner.skip("<h3>"));
  CHECK(scanner.skip("<li>"));
  CHECK(scanner.next() == "G");
}

TEST_CASE("TextScanner gives the text up to a mark, which stays, or through it, which goes") {
  TextScanner scanner("one<two<three");
  CHECK(scanner.upTo("<") == "one");
  CHECK(scanner.skip("<"));
  CHECK(scanner.through("<") == "two");
  CHECK(scanner.next() == "t");
}

TEST_CASE("TextScanner gives the rest of the text when the mark is not there") {
  TextScanner scanner("rest");
  CHECK(scanner.through("<") == "rest");
  CHECK(scanner.atEnd());
}
