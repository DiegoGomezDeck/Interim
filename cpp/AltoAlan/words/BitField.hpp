#ifndef BitField_hpp
#define BitField_hpp


class BitField {
private:
  const int _offset;
  const int _mask;

public:
  BitField(int offset, int width);

  int extractFrom(unsigned int word) const;

  bool isSetIn(unsigned int word) const;

};


#endif
