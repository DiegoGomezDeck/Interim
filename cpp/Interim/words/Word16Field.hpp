#ifndef Word16Field_hpp
#define Word16Field_hpp


class Word16Field {
private:
  const int _offset;
  const int _mask;

public:
  Word16Field(int offset, int width);

  int extractFrom(unsigned short word) const;

  bool isSetIn(unsigned short word) const;

  unsigned short wordOf(int value) const;

};


#endif
