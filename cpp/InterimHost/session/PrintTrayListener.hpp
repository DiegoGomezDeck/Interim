#ifndef PrintTrayListener_hpp
#define PrintTrayListener_hpp

class PrintTray;


class PrintTrayListener {
public:
  virtual ~PrintTrayListener() {
  }

  virtual void pagePrinted(const PrintTray& tray) = 0;

};


#endif
