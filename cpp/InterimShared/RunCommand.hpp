#ifndef RunCommand_hpp
#define RunCommand_hpp

#include <string>


class RunCommand {
private:
  static const char RETURN    = '\r';
  static const char BACKQUOTE = '`';

  std::string _label;
  std::string _text;

  bool runsItsLine() const;

public:
  RunCommand(const std::string& label, const std::string& text);

  const std::string& label() const;

  const std::string& text() const;

  std::string typed() const;

};


#endif
