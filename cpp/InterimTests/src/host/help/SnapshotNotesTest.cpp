#include "doctest.h"

#include "help/SnapshotNotes.hpp"


TEST_CASE("SnapshotNotes read as the description and, on a line of its own, who made it") {
  CHECK(SnapshotNotes("The mail is ready.", "Ada").text() == "The mail is ready.\nBy Ada");
}

TEST_CASE("SnapshotNotes with only one of the two read as that one, and with none are empty") {
  CHECK(SnapshotNotes("The mail is ready.", "").text() == "The mail is ready.");
  CHECK(SnapshotNotes("", "Ada").text() == "By Ada");
  CHECK(SnapshotNotes("", "").text() == "");
  CHECK(SnapshotNotes("", "").isEmpty());
  CHECK_FALSE(SnapshotNotes("", "Ada").isEmpty());
}

TEST_CASE("SnapshotNotes drop the spaces and lines typed around them, so that blanks alone are nothing") {
  CHECK(SnapshotNotes(" \n", "\t ").isEmpty());
  CHECK(SnapshotNotes("  Two\nlines \n", " Ada ").text() == "Two\nlines\nBy Ada");
}
