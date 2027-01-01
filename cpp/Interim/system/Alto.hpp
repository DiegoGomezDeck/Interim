#ifndef Alto_hpp
#define Alto_hpp

#include "audio/AudioDAC.hpp"
#include "audio/AudioSink.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/DispatchPROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "dover/PageSink.hpp"
#include "dover/SheetObserver.hpp"
#include "ethernet/EthernetStation.hpp"
#include "ethernet/EthernetTransceiver.hpp"
#include "ethernet/PacketEncapsulation.hpp"
#include "input/InputDevices.hpp"
#include "input/PacedInput.hpp"
#include "memory/MainMemory.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoSystem.hpp"
#include "utilityport/UtilityPort.hpp"
#include "utilityport/UtilityPortDevice.hpp"

#include <string>


class Alto : public EthernetStation {
private:
  static const int ONE_CYCLE = 1;

  const MicroInstructionROM _microcode;
  const ConstantROM         _constants;
  const DispatchPROM        _dispatch;
  InputDevices* const       _devices;
  PacedInput                _input;
  UtilityPort               _utilityPort;
  AudioDAC                  _dac;
  MainMemory* const         _mainMemory;
  AltoHardware              _machine;

public:
  Alto(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress, const AltoBoards& boards);

  ~Alto();

  AltoHardware* machine();

  InputDevices* devices();

  PacedInput* input();

  const MainMemory* mainMemory() const;

  const FrameBuffer& frameBuffer() const;

  void connectHostInterface(PacketEncapsulation* hostInterface);

  void plugInto(EthernetTransceiver* transceiver);

  void connectAudioSink(AudioSink* sink);

  void plugIntoUtilityPort(UtilityPortDevice* device);

  void connectPageSink(PageSink* pageSink);

  void connectSeekObserver(SeekObserver* observer);

  void connectSheetObserver(SheetObserver* observer);

  bool isPrinting() const;

  void loadPack(DiskUnit unit, DiskPack* pack);

  void loadTridentPack(int drive, DiskPack* pack);

  void cycle();

  void run(int cycles);

  long long cycles() const;

  bool isHalted() const;

  const std::string& haltReason() const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
