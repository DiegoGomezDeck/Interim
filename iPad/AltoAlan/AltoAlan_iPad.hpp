#ifndef AltoAlan_iPad_hpp
#define AltoAlan_iPad_hpp

#include "AltoAlanSession.hpp"
#include "AltoAlanSessionHost.hpp"
#include "InputDevices_iPad.hpp"
#include "HostPointer.hpp"
#include "Run.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"

#include <memory>
#include <string>

@class AltoScreenView;
@class InfoView;


class AltoAlan_iPad : public AltoAlanSessionHost {
private:
  const PROMImageFiles                _proms;
  const std::unique_ptr<DiskPackFile> _pack0;
  const std::unique_ptr<DiskPackFile> _pack1;
  AltoAlanSession                     _session;
  AltoScreenView* const               _screenView;
  InfoView* const                     _infoView;
  InfoView* const                     _panelInfoView;
  InputDevices_iPad                   _input;

  static std::unique_ptr<DiskPackFile> packAt(const std::string& path);

  void load(DiskUnit unit, DiskPackFile* pack);

public:
  AltoAlan_iPad(const std::string& promFolder, const Run& run, const std::string& restricted);

  AltoAlan_iPad(const AltoAlan_iPad&) = delete;

  AltoAlan_iPad& operator=(const AltoAlan_iPad&) = delete;

  void step();

  AltoScreenView* screenView() const;

  InfoView* infoView() const;

  InfoView* panelInfoView() const;

  InputDevices_iPad* input();

  HostPointer* pointer();

  const AltoScreen* screen() const;

  long long cycles() const;

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoIIActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

};


#endif
