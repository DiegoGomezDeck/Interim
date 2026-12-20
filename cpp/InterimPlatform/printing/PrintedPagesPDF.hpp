#ifndef PrintedPagesPDF_hpp
#define PrintedPagesPDF_hpp

#include "dover/PrintedPage.hpp"

#include <string>
#include <vector>


class PrintedPagesPDF {
private:
  static const int FIRST_PAGE_OBJECT = 3;
  static const int OBJECTS_PER_PAGE  = 3;
  static const int POINTS_PER_INCH   = 72;
  static const int OFFSET_DIGITS     = 10;
  static const int LETTER_WIDTH      = 612;
  static const int LETTER_HEIGHT     = 792;

  std::string         _pdf;
  std::vector<size_t> _offsets;

  PrintedPagesPDF();

  static std::string pageTree(int pages);

  static std::string page(int object);

  static std::string contents(const PrintedPage& page);

  static std::string image(const PrintedPage& page);

  static std::string stream(const std::string& dictionary, const std::string& data);

  static std::string points(int pixels, int bitsPerInch);

  void appendObject(const std::string& body);

  void appendCrossReferenceTable();

public:
  static std::vector<unsigned char> encode(const std::vector<const PrintedPage*>& pages);

};


#endif
