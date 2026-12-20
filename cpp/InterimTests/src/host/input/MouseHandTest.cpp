#include "doctest.h"

#include "input/AIMMouse.hpp"
#include "input/MouseHand.hpp"

#include <vector>


static const int NO_MOTION         = 0;
static const int Y_PLUS            = 2;
static const int X_MINUS           = 3;
static const int X_PLUS            = 6;
static const int MRT_WAKEUP_CYCLES = 224;
static const int HALF_FIELD_CYCLES = 49000;
static const int SHORTEST_TURN     = 2 * MRT_WAKEUP_CYCLES;

static std::vector<int> readEveryMRTWakeup(MouseHand& hand, AIMMouse& mouse, int cycles) {
  std::vector<int> codes;
  for (int cycle = 0; cycle < cycles; cycle += MRT_WAKEUP_CYCLES) {
    hand.elapse(MRT_WAKEUP_CYCLES);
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
  const std::vector<int> codes = readEveryMRTWakeup(hand, mouse, HALF_FIELD_CYCLES + MRT_WAKEUP_CYCLES);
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
  CHECK(lastReadOf(codes) * MRT_WAKEUP_CYCLES >= 299 * SHORTEST_TURN);
  CHECK(lastReadOf(codes) * MRT_WAKEUP_CYCLES < 300 * SHORTEST_TURN);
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
  CHECK(countOf(readEveryMRTWakeup(back, forth, HALF_FIELD_CYCLES), NO_MOTION) == HALF_FIELD_CYCLES / MRT_WAKEUP_CYCLES + 1);
  CHECK(countOf(readEveryMRTWakeup(added, more, HALF_FIELD_CYCLES), X_PLUS) == 4);
}
