#ifndef SoundSource_hpp
#define SoundSource_hpp


class SoundSource {
public:
  virtual ~SoundSource() {
  }

  virtual float nextLevel() = 0;

};


#endif
