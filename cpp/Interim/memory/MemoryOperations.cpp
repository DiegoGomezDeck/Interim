#include "MemoryOperations.hpp"


bool MemoryOperations::allows(MemoryOperation ready, MemoryOperation operation) {
  return (int) ready >= (int) operation;
}
