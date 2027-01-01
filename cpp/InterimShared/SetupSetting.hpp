#ifndef SetupSetting_hpp
#define SetupSetting_hpp

#include <string>
#include <vector>


class SetupSetting {
private:
  static const int NOT_A_WORD = -1;

  std::string              _name;
  std::vector<std::string> _words;
  std::string              _standard;

  SetupSetting(const std::string& name, const std::vector<std::string>& words, const std::string& standard);

  static SetupSetting switchNamed(const std::string& name);

public:
  static const std::string ON;
  static const std::string OFF;
  static const std::string TITLE_BARS;
  static const std::string CABLE_AND_DEVICES;
  static const std::string HARDWARE_SOUND;
  static const std::string FANS_AND_MOTORS;
  static const std::string ROOM_BUTTON;
  static const std::string ALTOS;
  static const std::string BACKGROUND;
  static const std::string BORDER;

  static std::vector<SetupSetting> all();

  static SetupSetting named(const std::string& name);

  const std::string& name() const;

  const std::vector<std::string>& words() const;

  const std::string& standard() const;

  bool isSwitch() const;

  int indexOf(const std::string& word) const;

  bool accepts(const std::string& word) const;

};


#endif
