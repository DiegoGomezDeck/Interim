#include "doctest.h"

#include "Glob.hpp"


TEST_CASE("Glob matches a URL as Playwright's routes do: ** any text, * any text within a path segment") {
  CHECK(Glob("**/ROM/AltoII/*").matches("http://127.0.0.1:4000/app/restricted/contralto2/ROM/AltoII/U55"));
  CHECK_FALSE(Glob("**/ROM/AltoII/*").matches("http://127.0.0.1:4000/app/restricted/contralto2/ROM/AltoII/more/U55"));
  CHECK(Glob("**/runs/games.json").matches("http://127.0.0.1:4000/app/runs/games.json"));
  CHECK_FALSE(Glob("**/runs/games.json").matches("http://127.0.0.1:4000/app/runs/games.json5"));
  CHECK(Glob("**/restricted/screenshots/*.png").matches("http://127.0.0.1:4000/app/restricted/screenshots/0.png"));
  CHECK(Glob("**/ROM/ACSOURCE.OLD").matches("http://127.0.0.1:4000/app/restricted/contralto2/ROM/ACSOURCE.OLD"));
  CHECK_FALSE(Glob("**/ROM/ACSOURCE.OLD").matches("http://127.0.0.1:4000/app/restricted/contralto2/ROM/ACSOURCExOLD"));
}
