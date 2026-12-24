#ifndef UprightSheet_hpp
#define UprightSheet_hpp

#include "dover/PrintedPage.hpp"

#include <string>
#include <vector>


class UprightSheet {
private:
  const std::vector<unsigned char> _png;
  const std::vector<unsigned char> _rows;

  bool isBlack(int row, int column) const;

  bool hasInk(int row) const;

public:
  explicit UprightSheet(const PrintedPage& page);

  int linesOfText() const;

  int barsAcross(int row) const;

  std::string writeTo(const std::string& file) const;

};


#endif
