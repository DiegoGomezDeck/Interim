#ifndef AltoHardware_hpp
#define AltoHardware_hpp

#include "cpu/ClockStopObserver.hpp"
#include "cpu/ConstantMemory.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/DispatchMemory.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/Mouse.hpp"
#include "cpu/PARTFunctions.hpp"
#include "cpu/PriorityEncoderPARTWakeup.hpp"
#include "cpu/Processor.hpp"
#include "cpu/Registers.hpp"
#include "cpu/SystemType.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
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
#include "dover/ContrAltoScanLineTiming.hpp"
#include "dover/DoverEngine.hpp"
#include "dover/PageSink.hpp"
#include "dover/TTLROSAdapter.hpp"
#include "ethernet/EthernetController.hpp"
#include "ethernet/EthernetFunctions.hpp"
#include "ethernet/EthernetTransceiver.hpp"
#include "ethernet/PacketEncapsulation.hpp"
#include "memory/MainMemory.hpp"
#include "microcode/Task.hpp"
#include "orbit/JumperedROSCable.hpp"
#include "orbit/OrbitController.hpp"
#include "orbit/OrbitFunctions.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/CycleClock.hpp"
#include "timing/ScheduledEvents.hpp"
#include "timing/Scheduler.hpp"
#include "trident/TridentController.hpp"
#include "trident/TridentInputFunctions.hpp"
#include "trident/TridentOutputFunctions.hpp"

#include <string>


class AltoHardware {
private:
  MainMemory* const         _mainMemory;
  Processor                 _processor;
  PARTFunctions             _partFunctions;
  PriorityEncoderPARTWakeup _partWakeup;
  Scheduler                 _scheduler;
  DiskController            _diskController;
  KSECFunctions             _ksecFunctions;
  KWDFunctions              _kwdFunctions;
  EthernetController        _ethernetController;
  EthernetFunctions         _ethernetFunctions;
  DisplayController         _displayController;
  DWTFunctions              _dwtFunctions;
  DHTFunctions              _dhtFunctions;
  DVTFunctions              _dvtFunctions;
  CURTFunctions             _curtFunctions;
  MRTFunctions              _mrtFunctions;
  TridentController         _tridentController;
  TridentOutputFunctions    _tridentOutputFunctions;
  TridentInputFunctions     _tridentInputFunctions;
  ContrAltoScanLineTiming   _scanLineTiming;
  DoverEngine               _doverEngine;
  TTLROSAdapter             _rosAdapter;
  JumperedROSCable          _jumperedROSCable;
  OrbitController           _orbitController;
  OrbitFunctions            _orbitFunctions;
  ScheduledEvents           _events;
  const bool                _tridentBoard;
  const bool                _orbitBoard;

  void connectDevices();

  void connectTridentBoard();

  void connectOrbitBoard();

public:
  static const int DEFAULT_HOST_ADDRESS = 042;

  AltoHardware(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, MainMemory* mainMemory, const SystemType* systemType, const ControlMemoryConfiguration* controlMemory, const DispatchMemory* dispatch, int hostAddress, bool tridentBoard, bool orbitBoard);

  const Processor& processor() const;

  Registers& loadableRegisters();

  const MainMemory& mainMemory() const;

  const FrameBuffer& frameBuffer() const;

  const CycleClock* clock() const;

  void loadPack(DiskUnit unit, DiskPack* pack);

  bool hasTridentBoard() const;

  bool hasOrbitBoard() const;

  void loadTridentPack(int drive, DiskPack* pack);

  void connectPageSink(PageSink* pageSink);

  void jumperROSCable();

  TaskSpecificFunctions* taskSpecificFunctions(Task task) const;

  void connect(Task task, TaskSpecificFunctions* functions);

  void connectMouse(Mouse* mouse);

  void connectClockStopObserver(ClockStopObserver* observer);

  void connectHostInterface(PacketEncapsulation* hostInterface);

  void connectTransceiver(EthernetTransceiver* transceiver);

  bool isHalted() const;

  const std::string& haltReason() const;

  void cycle();

  void run(int cycles);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
