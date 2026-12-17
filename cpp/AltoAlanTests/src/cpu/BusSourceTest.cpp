#include "doctest.h"

#include "cpu/BusSource.hpp"


TEST_CASE("BusSource codes are the BS values of manual 2.1 and appendix A, the two task-specific ones included, so that any 3-bit BS is a BusSource") {
  CHECK((int) BusSource::READ_R          == 0);
  CHECK((int) BusSource::LOAD_R          == 1);
  CHECK((int) BusSource::NONE            == 2);
  CHECK((int) BusSource::TASK_SPECIFIC_3 == 3);
  CHECK((int) BusSource::TASK_SPECIFIC_4 == 4);
  CHECK((int) BusSource::READ_MD         == 5);
  CHECK((int) BusSource::READ_MOUSE      == 6);
  CHECK((int) BusSource::READ_DISP       == 7);
}
