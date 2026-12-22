#ifndef CycledMachineSpy_hpp
#define CycledMachineSpy_hpp

#include "ethernet/EthernetTransceiver.hpp"
#include "room/CycledMachine.hpp"

#include <stddef.h>
#include <string>
#include <vector>


class CycledMachineSpy : public CycledMachine {
private:
  const std::string         _name;
  std::vector<std::string>* _events;
  int                       _cyclesBeforeHalting;
  EthernetTransceiver*      _transceiver;

public:
  CycledMachineSpy(const std::string& name, std::vector<std::string>* events, int cyclesBeforeHalting) :
    _name(name),
    _events(events),
    _cyclesBeforeHalting(cyclesBeforeHalting),
    _transceiver(NULL)
  {
  }

  bool isPlugged() const {
    return _transceiver != NULL;
  }

  EthernetTransceiver* transceiver() const {
    return _transceiver;
  }

  void plugInto(EthernetTransceiver* transceiver) override {
    _transceiver = transceiver;
  }

  void startFrame(double startMillis) override {
    _events->push_back(_name + " starts at " + std::to_string(startMillis));
  }

  void cycle() override {
    _events->push_back(_name + " cycles");
    _cyclesBeforeHalting--;
  }

  void endFrame() override {
    _events->push_back(_name + " ends");
  }

  bool isHalted() const override {
    return _cyclesBeforeHalting <= 0;
  }

};


#endif
