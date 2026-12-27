#ifndef HelpHTML_hpp
#define HelpHTML_hpp

#include "help/TextScanner.hpp"

#include <string>
#include <vector>


class HelpHTML {
private:
  static const std::string STEP;
  static const std::string TITLE;
  static const std::string COMMAND;
  static const std::string COMMAND_END;

  const std::vector<std::string> _labels;
  TextScanner                    _fragment;
  size_t                         _machine;
  bool                           _isStepUntitled;
  std::string                    _html;

  void addNext();

  void addStep();

  void addTitle();

  void addButton();

  bool namesItsMachine() const;

  static std::string replaced(const std::string& text, char character, const std::string& entity);

public:
  HelpHTML(const std::string& fragment, const std::vector<std::string>& labels);

  std::string text();

  static std::string buttonThatTypes(const std::string& command, size_t machine);

  static std::string escaped(const std::string& plain);

};


#endif
