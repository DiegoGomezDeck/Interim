#ifndef InterimSession_hpp
#define InterimSession_hpp

#include "audio/AudioSink.hpp"
#include "audio/NoAudioSink.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "dover/PrintedPage.hpp"
#include "ethernet/EthernetTransceiver.hpp"
#include "hardwaresound/HardwareNoiseSink.hpp"
#include "hardwaresound/NoHardwareNoiseSink.hpp"
#include "hardwaresound/SeekNoises.hpp"
#include "hardwaresound/SheetNoises.hpp"
#include "hytype/HyTypePrinter.hpp"
#include "input/AltoKey.hpp"
#include "input/HostPointer.hpp"
#include "input/PacedInput.hpp"
#include "room/CycledMachine.hpp"
#include "room/FocusableMachine.hpp"
#include "room/SteppedMachine.hpp"
#include "screen/AltoScreen.hpp"
#include "session/EthernetCable.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/NoEthernetCable.hpp"
#include "session/PageQueue.hpp"
#include "session/PoweredAlto.hpp"
#include "session/PoweredScreen.hpp"
#include "session/PoweredTransceiver.hpp"
#include "session/PrintTray.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoSystem.hpp"

#include <map>
#include <string>
#include <vector>


class InterimSession : public FocusableMachine, public SteppedMachine, public CycledMachine {
private:
  const PROMImages* const                 _proms;
  const AltoSystem* const                 _system;
  const ControlMemoryConfiguration* const _controlMemory;
  const int                               _hostAddress;
  const AltoBoards                        _boards;
  PoweredAlto*                            _powered;
  PoweredScreen                           _screen;
  std::vector<AltoKey>                    _bootKeys;
  std::map<DiskUnit, DiskPack*>           _packs;
  std::map<int, DiskPack*>                _tridentPacks;
  NoAudioSink                             _noAudioSink;
  AudioSink*                              _audioSink;
  bool                                    _hasAudioDAC;
  bool                                    _hasLoudspeaker;
  NoHardwareNoiseSink                     _noNoises;
  HardwareNoiseSink*                      _noises;
  SeekNoises                              _seekNoises;
  SheetNoises                             _sheetNoises;
  HyTypePrinter*                          _hyTypePrinter;
  const HyTypeWork                        _noTyping;
  NoEthernetCable                         _noCable;
  const CableActivity                     _silence;
  EthernetCable*                          _cable;
  PoweredTransceiver*                     _transceiver;
  PrintTray                               _printTray;
  PageQueue                               _printedPages;
  InterimSessionHost* const               _host;
  bool                                    _isOff;
  bool                                    _haltedAtFrameStart;
  double                                  _frameStartMillis;

  PoweredAlto* coldAlto() const;

  void startCold();

  void connect(PoweredAlto* powered);

  void connectSoundOf(PoweredAlto* powered);

  void plugHyTypePrinterInto(PoweredAlto* powered);

  void tellThatItRuns();

  void tellThatItIsOff();

  void measureSpeed(double startMillis);

  void showHaltOnce(bool wasHalted);

public:
  InterimSession(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress, const AltoBoards& boards, InterimSessionHost* host);

  InterimSession(const InterimSession&) = delete;

  InterimSession& operator=(const InterimSession&) = delete;

  ~InterimSession();

  void holdBootKeys(const std::vector<AltoKey>& keys);

  void powerOff();

  void powerOn();

  bool isOff() const;

  AltoHardware* machine();

  void loadPack(DiskUnit unit, DiskPack* pack);

  void loadTridentPack(int drive, DiskPack* pack);

  void connectAudioSink(AudioSink* sink) override;

  void connectNoises(HardwareNoiseSink* noises);

  void plugAudioDAC();

  void plugLoudspeaker();

  void plugHyTypePrinter();

  void plugIntoCable(EthernetCable* cable);

  void missPackets();

  void deliverPrintedPages();

  const PrintTray& printTray() const;

  const HyTypeWork& typing() const;

  const CableActivity& cableActivity() const;

  void putBackInPrintTray(const PrintedPage& page);

  const AltoScreen* screen() const;

  PacedInput* input() override;

  HostPointer* pointer() override;

  void step() override;

  void plugInto(EthernetTransceiver* transceiver) override;

  void startFrame(double startMillis) override;

  void cycle() override;

  void endFrame() override;

  long long cycles() const override;

  bool isHalted() const override;

  const std::string& haltReason() const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
