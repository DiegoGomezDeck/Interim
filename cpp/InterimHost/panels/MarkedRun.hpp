#ifndef MarkedRun_hpp
#define MarkedRun_hpp

#include <string>


enum class RunMark {
  PLAIN,
  CODE
};

class MarkedRun {
private:
  std::string _text;
  RunMark     _mark;

public:
  MarkedRun(const std::string& text, bool isCode);

  const std::string& text() const;

  bool isCode() const;

  bool operator==(const MarkedRun& other) const;

};


#endif
