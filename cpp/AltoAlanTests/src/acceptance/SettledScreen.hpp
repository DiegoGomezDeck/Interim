#ifndef SettledScreen_hpp
#define SettledScreen_hpp


class SettledScreen {
public:
  static const int CAPACITY = 64;

private:
  const int    _window;
  const int    _majority;
  unsigned int _frames[CAPACITY];
  int          _sampled;

  int samplesShowing(unsigned int frame) const;

public:
  SettledScreen(int window, int majority);

  void sample(unsigned int frame);

  unsigned int frame() const;

  bool hasSettled() const;

};


#endif
