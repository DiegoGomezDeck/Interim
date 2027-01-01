#ifndef Run_hpp
#define Run_hpp

#include "Background.hpp"
#include "ResourceFiles.hpp"
#include "RunCommand.hpp"

#include <string>
#include <vector>


class Run {
private:
  static const std::string UDP_CABLE;

  const std::string              _file;
  const std::string              _name;
  const std::string              _description;
  const std::string              _help;
  const std::string              _screenshot;
  const std::string              _systemName;
  const std::string              _controlRAM;
  const int                      _hostAddress;
  const std::string              _ethernet;
  const std::string              _drive0;
  const std::string              _drive1;
  const bool                     _featured;
  const bool                     _printsOnDover;
  const std::string              _utilityPort;
  const bool                     _playsAudioDAC;
  const std::vector<std::string> _topics;
  const std::vector<RunCommand>  _commands;
  const std::vector<std::string> _tridents;
  const Background               _background;
  const std::string              _power;
  const std::string              _roms;
  const std::vector<std::string> _bootKeys;

  Run(const std::string& file, const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot,
      const std::string& systemName, const std::string& controlRAM, int hostAddress, const std::string& ethernet, const std::string& drive0,
      const std::string& drive1, bool featured, bool printsOnDover, const std::string& utilityPort, bool playsAudioDAC, const std::vector<std::string>& topics,
      const std::vector<RunCommand>& commands, const std::vector<std::string>& tridents, const Background& background, const std::string& power, const std::string& roms,
      const std::vector<std::string>& bootKeys);

public:
  static const std::string AUTO_AND_BUTTON;
  static const std::string AUTO;
  static const std::string BUTTON;
  static const std::string LOUDSPEAKER;
  static const std::string HYTYPE;

  Run(const std::string& file, const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot,
      const std::string& systemName, const std::string& controlRAM, int hostAddress, const std::string& ethernet, const std::string& drive0,
      const std::string& drive1, bool featured, bool printsOnDover, const std::string& utilityPort, bool playsAudioDAC, const std::vector<std::string>& topics,
      const std::vector<RunCommand>& commands, const std::vector<std::string>& tridents, const Background& background, const std::string& power, const std::string& roms);

  const std::string& file() const;

  const std::string& name() const;

  const std::string& description() const;

  const std::string& help() const;

  const std::string& screenshot() const;

  bool hasScreenshot() const;

  const std::string& systemName() const;

  const std::string& controlRAM() const;

  int hostAddress() const;

  Run onHostAddress(int hostAddress) const;

  Run onBackground(const Background& background) const;

  const std::string& ethernet() const;

  bool isOnUDPCable() const;

  const std::string& drive0() const;

  bool hasDrive0() const;

  const std::string& drive1() const;

  bool hasDrive1() const;

  Run withPacks(const std::string& drive0, const std::string& drive1) const;

  bool featured() const;

  bool printsOnDover() const;

  bool hasLoudspeaker() const;

  bool printsOnHyType() const;

  bool prints() const;

  bool lastSheetOnTop() const;

  bool playsAudioDAC() const;

  bool hasSound() const;

  const std::vector<std::string>& topics() const;

  const std::vector<RunCommand>& commands() const;

  const Background& background() const;

  bool startsByItself() const;

  bool hasPowerButton() const;

  const std::vector<std::string>& bootKeys() const;

  Run withBootKeys(const std::vector<std::string>& bootKeys) const;

  const std::string& roms() const;

  bool hasOwnROMs() const;

  bool hasTridentBoard() const;

  const std::vector<std::string>& tridents() const;

  std::string romFolderIn(const std::string& folder, const std::string& xeroxROMFolder) const;

  std::string drive0In(const std::string& restricted) const;

  std::string drive1In(const std::string& restricted) const;

  std::vector<std::string> tridentsIn(const std::string& restricted) const;

  std::string screenshotIn(const std::string& folder) const;

  std::vector<std::string> missingPacksIn(const std::string& restricted, const ResourceFiles* files) const;

  bool isAvailableIn(const std::string& restricted, const ResourceFiles* files) const;

  bool hasScreenshotIn(const std::string& folder, const ResourceFiles* files) const;

};


#endif
