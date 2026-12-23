#ifndef InterimSession_hpp
#define InterimSession_hpp

#include "audio/AudioSink.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "ethernet/EthernetTransceiver.hpp"
#include "input/HostPointer.hpp"
#include "input/PacedInput.hpp"
#include "room/CycledMachine.hpp"
#include "room/FocusableMachine.hpp"
#include "screen/AltoScreen.hpp"
#include "session/EthernetCable.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/NoEthernetCable.hpp"
#include "session/PoweredAlto.hpp"
#include "session/PrintTray.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoSystem.hpp"

#include <string>


class InterimSession : public FocusableMachine, public CycledMachine {
private:
  PoweredAlto               _powered;
  NoEthernetCable           _noCable;
  EthernetCable*            _cable;
  PrintTray                 _printTray;
  InterimSessionHost* const _host;
  bool                      _haltedAtFrameStart;
  double                    _frameStartMillis;

  void measureSpeed(double startMillis);

  void showHaltOnce(bool wasHalted);

public:
  InterimSession(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress, const AltoBoards& boards, InterimSessionHost* host);

  InterimSession(const InterimSession&) = delete;

  InterimSession& operator=(const InterimSession&) = delete;

  AltoHardware* machine();

  void loadPack(DiskUnit unit, DiskPack* pack);

  void loadTridentPack(int drive, DiskPack* pack);

  void connectAudioSink(AudioSink* sink) override;

  void plugLoudspeaker();

  void plugIntoCable(EthernetCable* cable);

  const PrintTray& printTray() const;

  const AltoScreen* screen() const;

  PacedInput* input() override;

  HostPointer* pointer() override;

  void step();

  void plugInto(EthernetTransceiver* transceiver) override;

  void startFrame(double startMillis) override;

  void cycle() override;

  void endFrame() override;

  long long cycles() const;

  bool isHalted() const override;

  const std::string& haltReason() const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
