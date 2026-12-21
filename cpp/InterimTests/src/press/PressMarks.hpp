#ifndef PressMarks_hpp
#define PressMarks_hpp


class PressMarks {
public:
  virtual ~PressMarks() {
  }

  virtual void showCharacter(int fontSet, int font, int character, double x, double y) = 0;

  virtual void showRectangle(double x, double y, double width, double height) = 0;

};


#endif
