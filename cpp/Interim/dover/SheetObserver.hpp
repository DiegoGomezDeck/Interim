#ifndef SheetObserver_hpp
#define SheetObserver_hpp


class SheetObserver {
public:
  virtual ~SheetObserver() {
  }

  virtual void sheetFed(long long cycle) = 0;

};


#endif
