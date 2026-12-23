#ifndef InputObserver_hpp
#define InputObserver_hpp


class InputObserver {
public:
  virtual ~InputObserver() {
  }

  virtual void inputArrived() = 0;

};


#endif
