#ifndef ButtonListener_hpp
#define ButtonListener_hpp


class ButtonListener {
public:
  virtual ~ButtonListener() {
  }

  virtual void buttonDown(int button) = 0;

  virtual void buttonUp(int button) = 0;

};


#endif
