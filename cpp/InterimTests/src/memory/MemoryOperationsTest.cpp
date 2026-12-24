#include "doctest.h"

#include "memory/MemoryOperations.hpp"


TEST_CASE("MemoryOperations allows an operation and those that get ready before it in a reference: MD_, _MD and the next MAR_ (manual 2.3 rules b, f and g)") {
  CHECK(MemoryOperations::allows(MemoryOperation::READ_MD, MemoryOperation::NONE));
  CHECK(MemoryOperations::allows(MemoryOperation::READ_MD, MemoryOperation::LOAD_MD));
  CHECK(MemoryOperations::allows(MemoryOperation::READ_MD, MemoryOperation::READ_MD));
  CHECK_FALSE(MemoryOperations::allows(MemoryOperation::READ_MD, MemoryOperation::LOAD_MAR));
}

TEST_CASE("MemoryOperations allows a microinstruction with no memory operation always") {
  CHECK(MemoryOperations::allows(MemoryOperation::NONE, MemoryOperation::NONE));
}
