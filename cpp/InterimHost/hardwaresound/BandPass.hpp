#ifndef BandPass_hpp
#define BandPass_hpp


class BandPass {
private:
  const double _width;
  const double _input;
  const double _output1Part;
  const double _output2Part;
  double       _input1;
  double       _input2;
  double       _output1;
  double       _output2;

  static double omega(double low, double high, int framesPerSecond);

  static double widthOf(double low, double high, int framesPerSecond);

public:
  BandPass(double low, double high, int framesPerSecond);

  double next(double input);

};


#endif
