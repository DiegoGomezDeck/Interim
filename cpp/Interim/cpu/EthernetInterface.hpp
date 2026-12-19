#ifndef EthernetInterface_hpp
#define EthernetInterface_hpp


class EthernetInterface {
public:
  virtual ~EthernetInterface() {
  }

  virtual unsigned short rsnf() const = 0;

  virtual void startf(unsigned short bus) = 0;

};


#endif
