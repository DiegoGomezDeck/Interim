#ifndef PressWidths_hpp
#define PressWidths_hpp


class PressWidths {
public:
  virtual ~PressWidths() {
  }

  virtual double width(int fontSet, int font, int character) const = 0;

};


#endif
