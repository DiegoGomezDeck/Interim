#ifndef Mouse_hpp
#define Mouse_hpp


class Mouse {
public:
  virtual ~Mouse() {
  }

  virtual int readMouse() = 0;

};


#endif
