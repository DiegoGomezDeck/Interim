#ifndef SingleMachineFocus_hpp
#define SingleMachineFocus_hpp

#include "audio/AudioSink.hpp"
#include "room/FocusableMachine.hpp"
#include "room/RoomFocus.hpp"

#include <vector>


class SingleMachineFocus : public RoomFocus {
private:
  static std::vector<FocusableMachine*> only(FocusableMachine* machine);

public:
  SingleMachineFocus(FocusableMachine* machine, AudioSink* speaker);

};


#endif
