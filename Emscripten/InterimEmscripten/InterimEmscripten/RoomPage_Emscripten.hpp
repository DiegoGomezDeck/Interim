#ifndef RoomPage_Emscripten_hpp
#define RoomPage_Emscripten_hpp

#include "AudioOutput_Emscripten.hpp"
#include "Room.hpp"
#include "RoomLane.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/MachineFocus.hpp"
#include "room/RoomView.hpp"

#include <emscripten/val.h>

#include <vector>


class RoomPage_Emscripten : public MachineFocus {
private:
  const int                   _machines;
  const std::vector<RoomLane> _lanes;
  const emscripten::val       _runs;
  AudioOutput_Emscripten      _audioOutput;
  RoomView                    _view;

  static emscripten::val runsOf(const Room& room);

public:
  RoomPage_Emscripten(const Room& room, const PageRect& page, const PageSize& alto, double gap, double caption);

  RoomPage_Emscripten(const RoomPage_Emscripten&) = delete;

  RoomPage_Emscripten& operator=(const RoomPage_Emscripten&) = delete;

  int size() const;

  RoomView* view();

  emscripten::val lanes() const;

  emscripten::val runs() const;

  void focus(int machine) override;

  void overview() override;

  void play(const emscripten::val& cycles, const emscripten::val& samples);

};


#endif
