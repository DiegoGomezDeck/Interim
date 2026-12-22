#include "RoomPage_Emscripten.hpp"

using emscripten::val;


static const int NOT_FOCUSED = -1;

RoomPage_Emscripten::RoomPage_Emscripten(const Room& room, const PageRect& page, const PageSize& alto, double gap, double caption) :
  _machines(room.size()),
  _lanes(room.lanes()),
  _audioOutput(),
  _view(this, room.size(), page, alto, gap, caption)
{
}

int RoomPage_Emscripten::size() const {
  return _machines;
}

RoomView* RoomPage_Emscripten::view() {
  return &_view;
}

val RoomPage_Emscripten::lanes() const {
  val lanes = val::array();
  for (const RoomLane& lane : _lanes) {
    val machines = val::array();
    for (int index = 0; index < lane.size(); index++) {
      machines.call<void>("push", lane.machine(index));
    }
    lanes.call<void>("push", machines);
  }
  return lanes;
}

void RoomPage_Emscripten::focus(int machine) {
  val::module_property("onRoomFocus")(machine);
}

void RoomPage_Emscripten::overview() {
  val::module_property("onRoomFocus")(NOT_FOCUSED);
}

void RoomPage_Emscripten::play(const val& cycles, const val& samples) {
  const std::vector<double>         stamps = emscripten::convertJSArrayToNumberVector<double>(cycles);
  const std::vector<unsigned short> levels = emscripten::convertJSArrayToNumberVector<unsigned short>(samples);
  for (size_t sample = 0; sample < stamps.size() && sample < levels.size(); sample++) {
    _audioOutput.sink()->writeSample((long long) stamps[sample], levels[sample]);
  }
}
