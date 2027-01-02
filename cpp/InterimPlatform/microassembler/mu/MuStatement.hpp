#ifndef MuStatement_hpp
#define MuStatement_hpp

#include <string>


class MuStatement {
private:
  const std::string _place;
  const std::string _text;

public:
  MuStatement(const std::string& place, const std::string& text);

  const std::string& place() const;

  const std::string& text() const;

};


#endif
