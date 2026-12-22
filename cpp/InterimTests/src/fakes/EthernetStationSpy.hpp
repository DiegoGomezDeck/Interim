#ifndef EthernetStationSpy_hpp
#define EthernetStationSpy_hpp

#include "ethernet/EthernetStation.hpp"
#include "ethernet/EthernetTransceiver.hpp"

#include <stddef.h>
#include <string>
#include <vector>


class EthernetStationSpy : public EthernetStation {
private:
  const std::string         _name;
  std::vector<std::string>* _turns;
  int                       _cyclesBeforeHalting;
  EthernetTransceiver*      _transceiver;

public:
  EthernetStationSpy(const std::string& name, std::vector<std::string>* turns, int cyclesBeforeHalting) :
    _name(name),
    _turns(turns),
    _cyclesBeforeHalting(cyclesBeforeHalting),
    _transceiver(NULL)
  {
  }

  EthernetTransceiver* transceiver() const {
    return _transceiver;
  }

  void plugInto(EthernetTransceiver* transceiver) override {
    _transceiver = transceiver;
  }

  void cycle() override {
    _turns->push_back(_name);
    _cyclesBeforeHalting--;
  }

  bool isHalted() const override {
    return _cyclesBeforeHalting <= 0;
  }

};


#endif
