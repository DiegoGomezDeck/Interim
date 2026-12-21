#include "doctest.h"

#include "fakes/PressFileBuilder.hpp"
#include "press/PressFile.hpp"

#include <vector>


TEST_CASE("PressFile reads the parts its part directory lists, from the document directory in the file's last record: the password 27183, the part directory's record and the number of parts, and for each part its type, first record, records and padding (Press file format 2.3, 2.4)") {
  PressFileBuilder builder;
  builder.addPage("", {0, 1});
  builder.addPage("", {});
  builder.addFontDirectory({});
  const PressFile press(builder.words());
  REQUIRE(press.isPress());
  REQUIRE(press.parts() == 3);
  CHECK(press.part(0).type == PressPart::PAGE);
  CHECK(press.part(0).start == 0);
  CHECK(press.part(0).records == 1);
  CHECK(press.part(0).padding == 253);
  CHECK(press.part(1).start == 1);
  CHECK(press.part(2).type == PressPart::FONT_DIRECTORY);
  CHECK(press.part(2).start == 2);
}

TEST_CASE("PressFile is no Press file without the password 27183 in its last record (Press file format 2.4)") {
  const PressFile notPress(std::vector<unsigned short>(256, 0));
  CHECK_FALSE(notPress.isPress());
}

TEST_CASE("PressFile counts as its pages the parts of type 0, in the part directory's order (Press file format 2.3)") {
  PressFileBuilder builder;
  builder.addPage("", {});
  builder.addFontDirectory({});
  builder.addPage("", {});
  const PressFile press(builder.words());
  REQUIRE(press.pages().size() == 2);
  CHECK(press.pages()[0].start == 0);
  CHECK(press.pages()[1].start == 2);
}
