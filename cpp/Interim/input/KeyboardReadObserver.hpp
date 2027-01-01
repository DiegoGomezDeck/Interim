#ifndef KeyboardReadObserver_hpp
#define KeyboardReadObserver_hpp


class KeyboardReadObserver {
public:
  virtual ~KeyboardReadObserver() {
  }

  virtual void keyboardWordRead(int word) = 0;

};


#endif
