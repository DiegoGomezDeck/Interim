#ifndef SettledScreen_hpp
#define SettledScreen_hpp


class SettledScreen {
private:
  bool         _sampled;
  unsigned int _frame;
  int          _firstCycle;

public:
  SettledScreen();

  void sample(int cycle, unsigned int frame);

  unsigned int frame() const;

  int settledCycles(int cycle) const;

};


#endif
