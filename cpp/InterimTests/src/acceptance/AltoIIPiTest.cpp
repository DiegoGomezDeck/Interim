#include "doctest.h"

#include "acceptance/PiRun.hpp"
#include "demos/CommittedMicrocode.hpp"
#include "files/PROMImageFiles.hpp"
#include "timing/AltoTiming.hpp"

#include <cstdlib>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const long long ONE_MILLISECOND_CYCLES = AltoTiming::CYCLES_PER_SECOND / 1000;

TEST_CASE("The pi microcode of Interim finds 2,035 decimals of pi on an Alto II with no disk, as many as ENIAC, shows its memory while it sums and then writes them on the screen") {
  const std::string    reference = PiRun::referenceDecimals();
  const PROMImageFiles proms(CommittedMicrocode::romFolder("pi"));
  PiRun                run(&proms);

  run.run(2 * PiRun::FRAME_CYCLES);
  int framesWithDotsOutOfThePicture = 0;
  while (!run.isSummed()) {
    framesWithDotsOutOfThePicture += run.isPictureInItsPlace() ? 0 : 1;
    run.run(PiRun::FRAME_CYCLES);
  }
  CHECK(framesWithDotsOutOfThePicture == 0);
  CHECK(!run.isFinished());
  MESSAGE("the sum takes " << run.alto()->cycles() << " cycles, or up to a frame less");

  while (!run.isFinished()) {
    run.run(PiRun::FRAME_CYCLES);
  }
  CHECK(run.decimals() == reference);
  CHECK(std::abs(run.ticks() * AltoTiming::MRT_WAKEUP_CYCLES - run.finishedCycle()) < ONE_MILLISECOND_CYCLES);
  MESSAGE("it finishes after " << run.ticks() << " ticks and " << run.finishedCycle() << " cycles");

  run.run(PiRun::FRAME_CYCLES);
  CHECK(run.screen() == reference);
  CHECK(!run.alto()->isHalted());
}

TEST_SUITE_END();
