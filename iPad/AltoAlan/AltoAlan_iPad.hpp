#ifndef AltoAlan_iPad_hpp
#define AltoAlan_iPad_hpp

#include "AltoAlanSession.hpp"
#include "AltoAlanSessionHost.hpp"
#include "InputDevices_iPad.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"

#include <string>

@class AltoScreenView;


class AltoAlan_iPad : public AltoAlanSessionHost {
private:
  const PROMImageFiles       _proms;
  const OneKRAMConfiguration _controlMemory;
  DiskPackFile               _pack;
  AltoAlanSession            _session;
  AltoScreenView* const      _screenView;
  InputDevices_iPad          _input;

public:
  AltoAlan_iPad(const std::string& promFolder, const std::string& diskPath);

  AltoAlan_iPad(const AltoAlan_iPad&) = delete;

  AltoAlan_iPad& operator=(const AltoAlan_iPad&) = delete;

  void step();

  AltoScreenView* screenView() const;

  InputDevices_iPad* input();

  const AltoScreen* screen() const;

  long long cycles() const;

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoIIActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

};


#endif
