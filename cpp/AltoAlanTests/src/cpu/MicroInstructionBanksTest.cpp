#include "doctest.h"

#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionBanks.hpp"
#include "cpu/Task.hpp"


static const unsigned short NO_FUNCTION_HIGH = 010;
static const unsigned short ROM_LOW          = 0100111;
static const unsigned short RAM_LOW          = 0100222;
static const int            ROM_NEXT         = 0111;
static const int            RAM_NEXT         = 0222;
static const int            TASKS            = 16;

TEST_CASE("MicroInstructionBanks starts every task in ROM0, as the reset mode register's all ones do after power-up (manual 8.4)") {
  ControlRAM                  rom0;
  ControlRAM                  ram0;
  rom0.write(NO_FUNCTION_HIGH, ROM_LOW);
  const MicroInstructionBanks banks(&rom0, &ram0);
  for (int task = 0; task < TASKS; task++) {
    CHECK(banks.bank((Task) task) == MicroInstructionBank::ROM0);
    CHECK(banks.read((Task) task, 0).next() == ROM_NEXT);
  }
}
