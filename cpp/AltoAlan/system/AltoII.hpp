#ifndef AltoII_hpp
#define AltoII_hpp

#include "audio/AudioDAC.hpp"
#include "audio/AudioSink.hpp"
#include "cpu/ConstantMemory.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/Mouse.hpp"
#include "cpu/Processor.hpp"
#include "disk/DiskController.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "disk/KSECFunctions.hpp"
#include "disk/KWDFunctions.hpp"
#include "display/CURTFunctions.hpp"
#include "display/DHTFunctions.hpp"
#include "display/DVTFunctions.hpp"
#include "display/DWTFunctions.hpp"
#include "display/DisplayController.hpp"
#include "display/FrameBuffer.hpp"
#include "display/MRTFunctions.hpp"
#include "ethernet/EthernetController.hpp"
#include "ethernet/EthernetFunctions.hpp"
#include "ethernet/PacketEncapsulation.hpp"
#include "memory/IOArea.hpp"
#include "memory/MainMemory.hpp"
#include "timing/Scheduler.hpp"


class AltoII {
private:
  static const int DEFAULT_HOST_ADDRESS = 042;

  AudioDAC           _audioDAC;
  MainMemory         _mainMemory;
  Processor          _processor;
  Scheduler          _scheduler;
  DiskController     _diskController;
  KSECFunctions      _ksecFunctions;
  KWDFunctions       _kwdFunctions;
  EthernetController _ethernetController;
  EthernetFunctions  _ethernetFunctions;
  DisplayController  _displayController;
  DWTFunctions       _dwtFunctions;
  DHTFunctions       _dhtFunctions;
  DVTFunctions       _dvtFunctions;
  CURTFunctions      _curtFunctions;
  MRTFunctions       _mrtFunctions;

  void connectDevices();

public:
  AltoII(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, IOArea* ioArea);

  AltoII(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, IOArea* ioArea, int hostAddress);

  Processor& processor();

  MainMemory& mainMemory();

  const FrameBuffer& frameBuffer() const;

  void loadPack(DiskUnit unit, DiskPack* pack);

  void connectMouse(Mouse* mouse);

  void connectAudioSink(AudioSink* audioSink);

  void attachHostInterface(PacketEncapsulation* hostInterface);

  void cycle();

};


#endif
