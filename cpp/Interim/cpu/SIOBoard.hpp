#ifndef SIOBoard_hpp
#define SIOBoard_hpp


class SIOBoard {
public:
  virtual ~SIOBoard() {
  }

  virtual void startf(unsigned short bus) = 0;

};


#endif
