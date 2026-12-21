#ifndef MarkedRun_hpp
#define MarkedRun_hpp

#include <string>


enum class RunMark {
  PLAIN,
  CODE,
  UNLIT_LAMP,
  LIT_LAMP
};

class MarkedRun {
private:
  std::string _text;
  RunMark     _mark;

  MarkedRun(const std::string& text, RunMark mark);

public:
  MarkedRun(const std::string& text, bool isCode);

  static MarkedRun lamp(const std::string& text, bool lit);

  const std::string& text() const;

  bool isCode() const;

  bool isLamp() const;

  bool isLit() const;

  bool operator==(const MarkedRun& other) const;

};


#endif
