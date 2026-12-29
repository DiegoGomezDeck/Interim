#ifndef SheetsPDF_hpp
#define SheetsPDF_hpp

#include "dover/PrintedPage.hpp"
#include "printing/ByteSink.hpp"

#include <string>
#include <vector>


class SheetsPDF {
private:
  static const int FIRST_PAGE_OBJECT = 3;
  static const int OBJECTS_PER_PAGE  = 3;
  static const int POINTS_PER_INCH   = 72;
  static const int DECIMALS          = 4;
  static const int TEN_THOUSANDTHS   = 10000;
  static const int OFFSET_DIGITS     = 10;
  static const int LETTER_WIDTH      = 612;
  static const int LETTER_HEIGHT     = 792;

  ByteSink* const  _bytes;
  int              _size;
  std::vector<int> _offsets;

  explicit SheetsPDF(ByteSink* bytes);

  static std::string pageTree(int pages);

  static std::string page(int object);

  static std::string placing(const PrintedPage& sheet);

  static std::string points(int pixels, int bitsPerInch);

  static std::string padded(int number, int digits);

  void addByte(int value);

  void add(const std::string& text);

  void addHeader();

  void beginObject();

  void endObject();

  void addObject(const std::string& body);

  void beginStream(const std::string& dictionary, int length);

  void endStream();

  void addContents(const PrintedPage& sheet);

  void addImage(const PrintedPage& sheet);

  void addCrossReferenceTable();

public:
  static void write(const std::vector<const PrintedPage*>& sheets, ByteSink* bytes);

};


#endif
