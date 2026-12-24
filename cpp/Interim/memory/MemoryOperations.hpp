#ifndef MemoryOperations_hpp
#define MemoryOperations_hpp

#include "memory/MemoryOperation.hpp"


class MemoryOperations {
public:
  static bool allows(MemoryOperation ready, MemoryOperation operation);

};


#endif
