#ifndef SetupValues_hpp
#define SetupValues_hpp

#include <map>
#include <string>


class SetupValues {
private:
  std::map<std::string, std::string> _words;

  explicit SetupValues(const std::map<std::string, std::string>& words);

public:
  SetupValues();

  static SetupValues ofInterim();

  bool isEmpty() const;

  bool has(const std::string& setting) const;

  const std::string& word(const std::string& setting) const;

  bool isOn(const std::string& setting) const;

  SetupValues with(const std::string& setting, const std::string& word) const;

  SetupValues withSwitch(const std::string& setting, bool on) const;

  SetupValues without(const std::string& setting) const;

  SetupValues over(const SetupValues& under) const;

  bool areThoseOf(const SetupValues& that) const;

};


#endif
