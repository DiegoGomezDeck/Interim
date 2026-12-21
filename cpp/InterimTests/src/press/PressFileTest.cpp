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

TEST_CASE("PressFile reads its font directory's entries, up to the zero word after the last: font set, font, family, face, size in points and rotation in minutes (Press file format 2.2)") {
  PressFileBuilder builder;
  builder.addPage("", {});
  builder.addFontDirectory({PressFileBuilder::font(0, 0, "HELVETICA", 0, 10, 0), PressFileBuilder::font(1, 7, "TIMESROMAN", 2, 8, 5400)});
  const PressFile              press(builder.words());
  const std::vector<PressFont> fonts = press.fonts();
  REQUIRE(fonts.size() == 2);
  CHECK(fonts[0].family == "HELVETICA");
  CHECK(fonts[0].size == 10);
  CHECK(fonts[1].set == 1);
  CHECK(fonts[1].font == 7);
  CHECK(fonts[1].family == "TIMESROMAN");
  CHECK(fonts[1].face == 2);
  CHECK(fonts[1].size == 8);
  CHECK(fonts[1].rotation == 5400);
}
