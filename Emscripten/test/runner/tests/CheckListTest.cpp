#include "doctest.h"

#include "CheckList.hpp"

#include <utility>
#include <vector>


TEST_CASE("CheckList takes the checks of another list after its own, and keeps them as they were") {
  CheckList checks;
  CheckList longOnes;
  Check*    first = checks.add([](Report&) {});
  Check*    long1 = longOnes.add([](Report&) {});
  Check*    long2 = longOnes.add([](Report&) {});
  checks.take(std::move(longOnes));
  Check* last = checks.add([](Report&) {});
  CHECK(checks.all() == std::vector<Check*>({ first, long1, long2, last }));
}
