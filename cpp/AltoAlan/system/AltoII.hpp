#ifndef AltoII_hpp
#define AltoII_hpp

#include "cpu/ConstantMemory.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/Processor.hpp"
#include "disk/DiskController.hpp"
#include "disk/DiskPack.hpp"
#include "disk/KSECFunctions.hpp"
#include "disk/KWDFunctions.hpp"
#include "ethernet/EthernetController.hpp"
#include "ethernet/EthernetFunctions.hpp"
#include "memory/IOArea.hpp"
#include "memory/MainMemory.hpp"
#include "timing/Scheduler.hpp"


class AltoII {
private:
  static const int HOST_ADDRESS = 042;

  MainMemory         _mainMemory;
  Processor          _processor;
  Scheduler          _scheduler;
  DiskController     _diskController;
  KSECFunctions      _ksecFunctions;
  KWDFunctions       _kwdFunctions;
  EthernetController _ethernetController;
  EthernetFunctions  _ethernetFunctions;

public:
  AltoII(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, IOArea* ioArea);

  Processor& processor();

  const MainMemory& mainMemory() const;

  void loadPack(int drive, DiskPack* pack);

  void cycle();

};


#endif
