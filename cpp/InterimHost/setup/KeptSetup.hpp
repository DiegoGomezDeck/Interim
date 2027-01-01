#ifndef KeptSetup_hpp
#define KeptSetup_hpp

#include "FlatJSONObject.hpp"
#include "SetupValues.hpp"

#include <string>
#include <vector>


class KeptSetup {
private:
  static const std::string SETUP;
  static const std::string SKIPS_SETUP;
  static const std::string ANSWERED;
  static const std::string SEPARATOR;

  SetupValues              _values;
  bool                     _skips;
  std::vector<SetupValues> _answered;

  KeptSetup(const SetupValues& values, bool skips, const std::vector<SetupValues>& answered);

  static KeptSetup in(const FlatJSONObject& record);

  static std::vector<SetupValues> answeredIn(const FlatJSONObject& record);

  std::string answeredText() const;

public:
  static KeptSetup none();

  static KeptSetup read(const std::string& text);

  bool isEmpty() const;

  const SetupValues& values() const;

  bool skips() const;

  bool hasAnswered(const SetupValues& proposal) const;

  KeptSetup with(const SetupValues& values, bool skips) const;

  KeptSetup answering(const SetupValues& proposal) const;

  std::string text() const;

};


#endif
