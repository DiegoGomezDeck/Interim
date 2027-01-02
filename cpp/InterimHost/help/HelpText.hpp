#ifndef HelpText_hpp
#define HelpText_hpp

#include "help/HelpTurns.hpp"

#include <map>
#include <string>
#include <vector>


class HelpText {
private:
  static const std::string INCLUDE;
  static const std::string INCLUDE_END;
  static const std::string DESCRIPTION;
  static const std::string DESCRIPTION_END;

  const std::string _fragment;

  static bool has(const std::vector<std::string>& names, const std::string& name);

public:
  explicit HelpText(const std::string& fragment);

  std::vector<std::string> sections() const;

  HelpText with(const std::map<std::string, std::string>& sections) const;

  HelpText description() const;

  HelpText withoutDescription() const;

  HelpText startedFrom(const std::string& snapshotFile) const;

  HelpTurns turns(const std::vector<std::string>& labels) const;

  std::string html(const std::vector<std::string>& labels) const;

};


#endif
