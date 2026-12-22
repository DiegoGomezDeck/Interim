#ifndef AltoISystemType_hpp
#define AltoISystemType_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/SystemType.hpp"
#include "memory/MainMemory.hpp"
#include "memory/MemoryInterface.hpp"


class AltoISystemType : public SystemType {
public:
  MemoryInterface* newMemoryInterface(MainMemory* mainMemory) const;

  bool clearsWAKEMRT(const MicroInstruction& instruction) const;

};


#endif
