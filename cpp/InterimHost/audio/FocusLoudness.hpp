#ifndef FocusLoudness_hpp
#define FocusLoudness_hpp


class FocusLoudness {
private:
  static constexpr double OTHERS = -3;

  const float _others;
  int         _focused;

public:
  FocusLoudness();

  void focus(int alto);

  float of(int alto) const;

};


#endif
