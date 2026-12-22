#include "doctest.h"

#include "BackgroundColor.hpp"

#include <string>
#include <vector>


TEST_CASE("BackgroundColor gives the red, green and blue of a color written as the web writes it, #rrggbb") {
  const BackgroundColor green("#24483e");
  CHECK(green.red() == 0x24);
  CHECK(green.green() == 0x48);
  CHECK(green.blue() == 0x3e);
}

TEST_CASE("BackgroundColor reads hexadecimal digits in either case") {
  CHECK(BackgroundColor::isBackgroundColor("#ABCDEF"));
  CHECK(BackgroundColor("#ABCDEF").red() == 0xab);
}

TEST_CASE("BackgroundColor tells a light color, which takes a dark text, from a dark one, as the eye weighs red, green and blue (ITU-R BT.601)") {
  CHECK(BackgroundColor("#ffffff").isLight());
  CHECK(BackgroundColor("#f3ead2").isLight());
  CHECK(BackgroundColor("#00ff00").isLight());
  CHECK_FALSE(BackgroundColor("#ff0000").isLight());
  CHECK_FALSE(BackgroundColor("#0000ff").isLight());
  CHECK_FALSE(BackgroundColor("#24483e").isLight());
  CHECK_FALSE(BackgroundColor("#000000").isLight());
}

TEST_CASE("BackgroundColor refuses what is not a # and six hexadecimal digits") {
  const std::vector<std::string> refused = { "", "#", "24483e", "#24483", "#24483e0", "#24483g", "#248", "green", " #24483e" };
  for (const std::string& text : refused) {
    INFO(text);
    CHECK_FALSE(BackgroundColor::isBackgroundColor(text));
  }
}

TEST_CASE("BackgroundColor says what it reads, in the words RunJSON refuses a backgroundColor with") {
  CHECK(BackgroundColor::complaintAbout("\"green\"") == "\"green\": it is a color written \"#rrggbb\", in hexadecimal");
}
