#ifndef LobbyIcon_hpp
#define LobbyIcon_hpp

#include <string>


class LobbyIcon {
private:
  std::string _name;
  std::string _title;

  LobbyIcon(const std::string& name, const std::string& title);

public:
  static LobbyIcon ready();

  static LobbyIcon smalltalk();

  static LobbyIcon games();

  static LobbyIcon sound();

  static LobbyIcon printer();

  const std::string& name() const;

  const std::string& title() const;

};


#endif
