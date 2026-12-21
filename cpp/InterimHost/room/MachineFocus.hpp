#ifndef MachineFocus_hpp
#define MachineFocus_hpp


class MachineFocus {
public:
  virtual ~MachineFocus() {
  }

  virtual void focus(int machine) = 0;

  virtual void overview() = 0;

};


#endif
