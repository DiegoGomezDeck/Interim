#ifndef NoKeyboardReadObserver_hpp
#define NoKeyboardReadObserver_hpp

#include "input/KeyboardReadObserver.hpp"


class NoKeyboardReadObserver : public KeyboardReadObserver {
public:
  void keyboardWordRead(int word);

};


#endif
