#ifndef Interim_iOS_hpp
#define Interim_iOS_hpp

#include "AudioOutput_iOS.hpp"
#include "BonjourPeers_iOS.hpp"
#include "InputDevices_iOS.hpp"
#include "Run.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "files/TridentPackFiles.hpp"
#include "input/HostPointer.hpp"
#include "network/PeerCable.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"

#include <memory>
#include <string>

@class AltoScreenView;
@class InfoView;


class Interim_iOS : public InterimSessionHost {
private:
  const PROMImageFiles                    _proms;
  const std::unique_ptr<DiskPackFile>     _pack0;
  const std::unique_ptr<DiskPackFile>     _pack1;
  const TridentPackFiles                  _tridentPacks;
  const std::unique_ptr<PeerCable>        _peerCable;
  const std::unique_ptr<BonjourPeers_iOS> _bonjourPeers;
  AudioOutput_iOS                         _audioOutput;
  InterimSession                          _session;
  AltoScreenView* const                   _screenView;
  InfoView* const                         _infoView;
  InfoView* const                         _panelInfoView;
  InputDevices_iOS                        _input;

  static std::unique_ptr<DiskPackFile> packAt(const std::string& path);

  static std::unique_ptr<PeerCable> peerCableFor(const Run& run);

  static std::unique_ptr<BonjourPeers_iOS> bonjourPeersOf(PeerCable* cable);

  void load(DiskUnit unit, DiskPackFile* pack);

  void connectTrident();

public:
  Interim_iOS(const std::string& promFolder, const Run& run, const std::string& restricted);

  Interim_iOS(const Interim_iOS&) = delete;

  Interim_iOS& operator=(const Interim_iOS&) = delete;

  void step();

  AltoScreenView* screenView() const;

  InfoView* infoView() const;

  InfoView* panelInfoView() const;

  InputDevices_iOS* input();

  HostPointer* pointer();

  const AltoScreen* screen() const;

  const PeerCable* peerCable() const;

  long long cycles() const;

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoHardwareActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

};


#endif
