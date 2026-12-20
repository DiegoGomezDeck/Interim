#ifndef RandomSource_hpp
#define RandomSource_hpp


class RandomSource {
public:
  virtual ~RandomSource() {
  }

  virtual int below(int bound) = 0;

};


#endif
