#include "doctest.h"

#include "fakes/InputObserverSpy.hpp"
#include "input/AIMMouse.hpp"
#include "input/MouseHand.hpp"
#include "timing/AltoTiming.hpp"

#include <vector>


static const int NO_MOTION         = 0;
static const int Y_PLUS            = 2;
static const int X_MINUS           = 3;
static const int X_PLUS            = 6;
static const int HALF_FIELD_CYCLES = 49000;
static const int SHORTEST_TURN     = 2 * AltoTiming::MRT_WAKEUP_CYCLES;

static std::vector<int> readEveryMRTWakeup(MouseHand& hand, AIMMouse& mouse, int cycles) {
  std::vector<int> codes;
  for (int cycle = 0; cycle < cycles; cycle += AltoTiming::MRT_WAKEUP_CYCLES) {
    hand.elapse(AltoTiming::MRT_WAKEUP_CYCLES);
    codes.push_back(mouse.readMouse());
  }
  return codes;
}

static int countOf(const std::vector<int>& codes, int code) {
  int count = 0;
  for (const int read : codes) {
    count += read == code ? 1 : 0;
  }
  return count;
}

static int lastReadOf(const std::vector<int>& codes) {
  int last = -1;
  int read = 0;
  for (const int code : codes) {
    last = code != NO_MOTION ? read : last;
    read++;
  }
  return last;
}

TEST_CASE("MouseHand turns no encoder until it is moved") {
  AIMMouse  mouse;
  MouseHand hand(&mouse);
  CHECK_FALSE(hand.isMoving());
  const std::vector<int> codes = readEveryMRTWakeup(hand, mouse, HALF_FIELD_CYCLES);
  CHECK(countOf(codes, NO_MOTION) == (int) codes.size());
}

TEST_CASE("MouseHand turns an encoder count by count spread over half a field, 49000 cycles, about as long as ContrAlto 2's pacing takes for a move at the 26,260 MRT reads a second of the Alto (manual 3.3)") {
  AIMMouse  mouse;
  MouseHand hand(&mouse);
  hand.move(7, 0);
  CHECK(hand.isMoving());
  CHECK(hand.cyclesToTurn() == HALF_FIELD_CYCLES / 7 / 4);
  const std::vector<int> codes = readEveryMRTWakeup(hand, mouse, HALF_FIELD_CYCLES);
  CHECK(countOf(codes, X_PLUS) == 7);
  CHECK(countOf(codes, NO_MOTION) == (int) codes.size() - 7);
  CHECK_FALSE(hand.isMoving());
}

TEST_CASE("MouseHand turns the Y encoder half a count's time after the X encoder, so a move as far in X as in Y never turns both between two MRT reads and MRT never takes a diagonal code from it") {
  const int dxs[] = { 5, -5, 200 };
  const int dys[] = { 5, 5, 200 };
  for (int move = 0; move < 3; move++) {
    AIMMouse  mouse;
    MouseHand hand(&mouse);
    hand.move(dxs[move], dys[move]);
    const std::vector<int> codes = readEveryMRTWakeup(hand, mouse, 2 * HALF_FIELD_CYCLES);
    CHECK(countOf(codes, dxs[move] > 0 ? X_PLUS : X_MINUS) == dys[move]);
    CHECK(countOf(codes, Y_PLUS) == dys[move]);
  }
}

TEST_CASE("MouseHand turns an encoder no sooner than an MRT wakeup, 224 cycles, after the other one, so that MRT takes no diagonal code from a move whose counts would otherwise meet, as at (-1, +3), and gets no code 5, which TX5 adds as 2 down (AltoIICode3.mu)") {
  AIMMouse  mouse;
  MouseHand hand(&mouse);
  hand.move(-1, 3);
  const std::vector<int> codes = readEveryMRTWakeup(hand, mouse, HALF_FIELD_CYCLES + AltoTiming::MRT_WAKEUP_CYCLES);
  CHECK(countOf(codes, X_MINUS) == 1);
  CHECK(countOf(codes, Y_PLUS) == 3);
  CHECK(countOf(codes, 5) == 0);
}

TEST_CASE("MouseHand turns an encoder at most a count every two MRT wakeups, 448 cycles, so that MADR.A32 never sees two counts of it between two reads and loses them: 300 counts take 300 times 448 cycles") {
  AIMMouse  mouse;
  MouseHand hand(&mouse);
  hand.move(-300, 0);
  const std::vector<int> codes = readEveryMRTWakeup(hand, mouse, 4 * HALF_FIELD_CYCLES);
  CHECK(countOf(codes, X_MINUS) == 300);
  CHECK(lastReadOf(codes) * AltoTiming::MRT_WAKEUP_CYCLES >= 299 * SHORTEST_TURN);
  CHECK(lastReadOf(codes) * AltoTiming::MRT_WAKEUP_CYCLES < 300 * SHORTEST_TURN);
}

TEST_CASE("MouseHand adds a move to what is left of the one it is turning, and moves the other way cancel, as on a desk") {
  AIMMouse  forth;
  AIMMouse  more;
  MouseHand back(&forth);
  MouseHand added(&more);
  back.move(4, 0);
  back.move(-4, 0);
  added.move(3, 0);
  readEveryMRTWakeup(added, more, HALF_FIELD_CYCLES / 3);
  added.move(2, 0);
  CHECK_FALSE(back.isMoving());
  CHECK(countOf(readEveryMRTWakeup(back, forth, HALF_FIELD_CYCLES), NO_MOTION) == HALF_FIELD_CYCLES / AltoTiming::MRT_WAKEUP_CYCLES + 1);
  CHECK(countOf(readEveryMRTWakeup(added, more, HALF_FIELD_CYCLES), X_PLUS) == 4);
}

static int cyclesToTheNextTurn(MouseHand& hand, AIMMouse& mouse) {
  int cycles = 0;
  int code   = NO_MOTION;
  while (code == NO_MOTION && cycles < HALF_FIELD_CYCLES) {
    hand.elapse(1);
    code = mouse.readMouse();
    cycles++;
  }
  return cycles;
}

TEST_CASE("MouseHand keeps two MRT wakeups, 448 cycles, between two counts of an encoder when a move arrives just after the first of them") {
  AIMMouse  mouse;
  MouseHand hand(&mouse);
  hand.move(200, 0);
  cyclesToTheNextTurn(hand, mouse);
  hand.move(200, 0);
  CHECK(cyclesToTheNextTurn(hand, mouse) == SHORTEST_TURN);
}

TEST_CASE("MouseHand keeps those 448 cycles too when the count before the move was the last of the one before") {
  AIMMouse  mouse;
  MouseHand hand(&mouse);
  hand.move(1, 0);
  cyclesToTheNextTurn(hand, mouse);
  hand.move(200, 0);
  CHECK(cyclesToTheNextTurn(hand, mouse) == SHORTEST_TURN);
}

TEST_CASE("MouseHand keeps an MRT wakeup, 224 cycles, between the counts of the two encoders when a move of one arrives just after the other turned") {
  AIMMouse  mouse;
  MouseHand hand(&mouse);
  hand.move(0, 200);
  cyclesToTheNextTurn(hand, mouse);
  hand.move(200, 0);
  CHECK(cyclesToTheNextTurn(hand, mouse) == (int) AltoTiming::MRT_WAKEUP_CYCLES);
}

TEST_CASE("MouseHand keeps two MRT wakeups, 448 cycles, between a count left and a count down, whichever comes first, as the display and the disk hold MRT up to 373 cycles from one MOUSE read to the next and TX5 adds 2 to MOUSEY for both at once (AltoIICode3.mu)") {
  AIMMouse  leftMouse;
  AIMMouse  downMouse;
  MouseHand leftThenDown(&leftMouse);
  MouseHand downThenLeft(&downMouse);
  leftThenDown.move(-200, 0);
  cyclesToTheNextTurn(leftThenDown, leftMouse);
  leftThenDown.move(200, 200);
  CHECK(cyclesToTheNextTurn(leftThenDown, leftMouse) == SHORTEST_TURN);
  downThenLeft.move(0, 200);
  cyclesToTheNextTurn(downThenLeft, downMouse);
  downThenLeft.move(-200, -200);
  CHECK(cyclesToTheNextTurn(downThenLeft, downMouse) == SHORTEST_TURN);
}

TEST_CASE("MouseHand turns the two encoders by turns, 448 cycles apart, in a move as far left as down, so neither waits for the other to end") {
  AIMMouse  mouse;
  MouseHand hand(&mouse);
  hand.move(-200, 200);
  cyclesToTheNextTurn(hand, mouse);
  for (int count = 0; count < 100; count++) {
    CHECK(cyclesToTheNextTurn(hand, mouse) == SHORTEST_TURN);
  }
}

static std::vector<int> readWhileMovesArrive(MouseHand& hand, AIMMouse& mouse, int moves, int counts, int cyclesApart) {
  const int        end = (moves + 6) * HALF_FIELD_CYCLES + moves * cyclesApart;
  std::vector<int> codes;
  for (int cycle = 0; cycle < end; cycle++) {
    if (cycle % cyclesApart == 0 && cycle / cyclesApart < moves) {
      hand.move(counts, counts);
    }
    hand.elapse(1);
    if (cycle % AltoTiming::MRT_WAKEUP_CYCLES == 0) {
      codes.push_back(mouse.readMouse());
    }
  }
  return codes;
}

TEST_CASE("MouseHand loses no count and makes no diagonal of moves that arrive while it still turns the ones before, at whatever cycle between two MRT reads") {
  for (int cyclesApart = 101; cyclesApart < 60000; cyclesApart += 997) {
    AIMMouse               mouse;
    MouseHand              hand(&mouse);
    const std::vector<int> codes = readWhileMovesArrive(hand, mouse, 10, 25, cyclesApart);
    CAPTURE(cyclesApart);
    CHECK(countOf(codes, X_PLUS) == 250);
    CHECK(countOf(codes, Y_PLUS) == 250);
  }
}

TEST_CASE("MouseHand is at rest once it has ended its move and kept off the turns of both encoders the two MRT wakeups, 448 cycles, after its last count") {
  AIMMouse  mouse;
  MouseHand hand(&mouse);
  CHECK(hand.isAtRest());
  hand.move(1, 0);
  CHECK_FALSE(hand.isAtRest());
  hand.elapse(hand.cyclesToTurn());
  CHECK_FALSE(hand.isMoving());
  CHECK_FALSE(hand.isAtRest());
  hand.elapse(SHORTEST_TURN - 1);
  CHECK_FALSE(hand.isAtRest());
  hand.elapse(1);
  CHECK(hand.isAtRest());
}

TEST_CASE("MouseHand tells its observer of the counts it is given to move") {
  AIMMouse         mouse;
  MouseHand        hand(&mouse);
  InputObserverSpy observer;
  hand.connect(&observer);
  hand.move(1, 0);
  CHECK(observer.arrivals() == 1);
}
