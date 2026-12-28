#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/MouseButton.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool        SKIPPED          = !AltoIPROMs::present() || !AltoIIDisks::present("music.dsk") || !LongAcceptanceTests::requested();
static const long long   BOOT_CYCLES      = 60000000;
static const long long   MICROCODE_CYCLES = 150000000;
static const long long   SMALLTALK_CYCLES = 330000000;
static const long long   FILIN_CYCLES     = 350000000;
static const long long   ANSWER_CYCLES    = 100000000;
static const long long   EDITOR_CYCLES    = 200000000;
static const long long   PLAYING_CYCLES   = 150000000;
static const long long   LONG_PLAY_CYCLES = 700000000;
static const long long   HAND_CYCLES      = 6000000;
static const long long   PRESS_CYCLES     = 8000000;
static const long long   NOTE_CYCLES      = 12000000;
static const ScreenPoint ASIDE            = { 300, 600 };
static const ScreenPoint VOLUME           = { 72, 327 };
static const ScreenPoint VOLUME_START     = { 70, 120 };
static const ScreenPoint VOLUME_END       = { 460, 120 };
static const ScreenPoint TIMBRE_QUIT      = { 462, 327 };
static const ScreenPoint FIRST_VOICE      = { 88, 313 };
static const ScreenPoint SECOND_VOICE     = { 118, 313 };
static const ScreenPoint ONCE             = { 388, 313 };
static const ScreenPoint SCORE_QUIT       = { 388, 328 };
static const ScreenArea  SCORE            = { 33, 115, 510, 185 };
static const int         FIRST_NOTE_X     = 72;
static const int         SLOT_WIDTH       = 16;
static const int         SEMITONE_HEIGHT  = 3;
static const int         SCORE_BOTTOM     = 300;

struct Note {
  int         slot;
  int         pitch;
  MouseButton button;
};

static const std::vector<Note> MELODY = {
  { 0, 39, MouseButton::RED }, { 1, 39, MouseButton::BLUE }, { 2, 46, MouseButton::RED }, { 3, 46, MouseButton::BLUE },
  { 4, 48, MouseButton::RED }, { 5, 48, MouseButton::BLUE }, { 6, 46, MouseButton::RED }, { 7, 46, MouseButton::RED },
  { 8, 44, MouseButton::RED }, { 9, 44, MouseButton::BLUE }, { 10, 43, MouseButton::RED }, { 11, 43, MouseButton::BLUE },
  { 12, 41, MouseButton::RED }, { 13, 41, MouseButton::BLUE }, { 14, 39, MouseButton::RED }, { 15, 39, MouseButton::RED }
};

static const std::vector<Note> BASS = {
  { 0, 27, MouseButton::RED }, { 2, 31, MouseButton::RED }, { 4, 32, MouseButton::RED }, { 6, 31, MouseButton::RED },
  { 8, 29, MouseButton::RED }, { 10, 27, MouseButton::RED }, { 12, 22, MouseButton::RED }, { 14, 27, MouseButton::RED }
};

static const int         LOUDEST_ONE_VOICE = 10000;
static const Note        FREE_NOTE         = { 20, 44, MouseButton::RED };
static const std::string THE_FUGUE         = "Play the fugue";
static const std::string THE_PIECE         = "Play the piece";
static const std::string FEWER_VOICES      = "Play it with fewer voices";
static const std::string SONG              = "score-editor-song.snapshot";

static Room runNamed(const std::string& file) {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read(file, runs.text(file)));
}

static std::string snapshotPath(const std::string& name) {
  return InterimResources::folder() + "/restricted/snapshots/" + name;
}

static std::string readySnapshotOf(const std::string& run) {
  return run + "-ready.snapshot";
}

static bool withoutSnapshot(const std::string& name) {
  return !AltoIPROMs::present() || !std::filesystem::exists(snapshotPath(name));
}

class MusicianAtAnAlto {
private:
  const Room    _room;
  CabledRoomRun _roomRun;
  AudioSinkSpy  _sound;

  void moveTo(const ScreenPoint& point) {
    station().moveMouseTo(point);
    _roomRun.runFor(HAND_CYCLES);
  }

  void click(MouseButton button, const ScreenPoint& point, long long cycles) {
    moveTo(point);
    station().press(button);
    _roomRun.runFor(PRESS_CYCLES);
    station().release(button);
    _roomRun.runFor(cycles);
  }

public:
  explicit MusicianAtAnAlto(const std::string& run) :
    _room(runNamed(run)),
    _roomRun(_room),
    _sound()
  {
    station().session()->connectAudioSink(&_sound);
    _roomRun.runFor(BOOT_CYCLES);
    type("Answer the date", BOOT_CYCLES);
  }

  MusicianAtAnAlto(const std::string& run, const std::string& snapshot) :
    _room(runNamed(run)),
    _roomRun(_room, RoomSnapshot(snapshotPath(snapshot))),
    _sound()
  {
    station().session()->connectAudioSink(&_sound);
  }

  CabledStation& station() {
    return _roomRun.station(0);
  }

  void type(const std::string& label, long long cycles) {
    station().type(WebRooms::typedBy(_room.machine(0), label));
    _roomRun.runUntilTyped(0);
    _roomRun.runFor(cycles);
  }

  void choose(const ScreenPoint& point, long long cycles) {
    click(MouseButton::RED, point, cycles);
  }

  void dragAcross(const ScreenPoint& start, const ScreenPoint& end) {
    moveTo(start);
    station().press(MouseButton::RED);
    _roomRun.runFor(PRESS_CYCLES);
    moveTo(end);
    station().release(MouseButton::RED);
    _roomRun.runFor(ANSWER_CYCLES);
  }

  void write(const std::vector<Note>& notes) {
    for (const Note& note : notes) {
      click(note.button, { FIRST_NOTE_X + note.slot * SLOT_WIDTH, SCORE_BOTTOM - note.pitch * SEMITONE_HEIGHT }, NOTE_CYCLES);
    }
  }

  size_t samples() const {
    return _sound.samples().size();
  }

  std::vector<unsigned short> samplesSince(size_t first) const {
    return std::vector<unsigned short>(_sound.samples().begin() + (std::ptrdiff_t) first, _sound.samples().end());
  }

  std::vector<unsigned short> play(const std::string& order) {
    const size_t before = samples();
    type(order, PLAYING_CYCLES);
    return samplesSince(before);
  }

  void listen(long long cycles) {
    _roomRun.runFor(cycles);
  }

  bool isSilent() {
    const size_t before = samples();
    _roomRun.runFor(ANSWER_CYCLES);
    return samples() == before;
  }

};

static int loudnessOf(const std::vector<unsigned short>& samples) {
  REQUIRE(samples.size() > 1);
  const auto extremes = std::minmax_element(samples.begin() + 1, samples.end());
  return *extremes.second - *extremes.first;
}

TEST_CASE("TWANG, in the run twang.json, plays the fugue, RED stops it, and the fugue sounds with the cello and louder once its volume is drawn higher with the mouse, as its help says; written to build/InterimTests/twang.png" * doctest::skip(SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  MusicianAtAnAlto musician("twang.json");
  musician.type("Load the FM microcode and boot again", MICROCODE_CYCLES);
  musician.type("Start TWANG", SMALLTALK_CYCLES);
  musician.type("Read the fugue", FILIN_CYCLES);
  CHECK(loudnessOf(musician.play(THE_FUGUE)) > 0);
  musician.choose(ASIDE, ANSWER_CYCLES);
  CHECK(musician.isSilent());
  musician.type("Take the sound of a cello", EDITOR_CYCLES);
  const int cello = loudnessOf(musician.play(THE_FUGUE));
  musician.choose(ASIDE, ANSWER_CYCLES);
  musician.type("Open the curves of the cello", EDITOR_CYCLES);
  musician.station().writeScreen("twang.png");
  musician.choose(VOLUME, ANSWER_CYCLES);
  musician.dragAcross(VOLUME_START, VOLUME_END);
  musician.station().writeScreen("twang-volume.png");
  musician.choose(TIMBRE_QUIT, ANSWER_CYCLES);
  CHECK(loudnessOf(musician.play(THE_FUGUE)) > cello);
}

TEST_CASE("The score editor, in the run score-editor.json, writes two voices with the mouse, plays them, and reads back from the disk the song it kept, as its help says; written to build/InterimTests/score-editor.png" * doctest::skip(SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  MusicianAtAnAlto musician("score-editor.json");
  musician.type("Load the microcode and boot again", MICROCODE_CYCLES);
  musician.type("Start Smalltalk-72 with the editor", SMALLTALK_CYCLES);
  musician.type("Do without the organ keyboard", ANSWER_CYCLES);
  musician.type("Make a song of one voice", ANSWER_CYCLES);
  musician.type("Open it in the editor", ANSWER_CYCLES);
  musician.type("Give each square 16 sixtieths of a second", ANSWER_CYCLES);
  musician.write(MELODY);
  musician.choose(SECOND_VOICE, ANSWER_CYCLES);
  musician.type("Add a voice", ANSWER_CYCLES);
  musician.write(BASS);
  const size_t before = musician.samples();
  musician.choose(ONCE, ANSWER_CYCLES);
  CHECK(loudnessOf(musician.samplesSince(before)) > 0);
  musician.choose(FIRST_VOICE, ANSWER_CYCLES);
  const std::string written = musician.station().ink(SCORE);
  musician.station().writeScreen("score-editor.png");
  musician.choose(SCORE_QUIT, PLAYING_CYCLES);
  musician.type("Keep the song on the disk", FILIN_CYCLES);
  musician.type("Make a song of one voice", ANSWER_CYCLES);
  musician.type("Read the song from the disk", EDITOR_CYCLES);
  musician.type("Open it in the editor", EDITOR_CYCLES);
  musician.station().writeScreen("score-editor-read-back.png");
  CHECK(musician.station().ink(SCORE) == written);
}

TEST_CASE("The Sampling Music System, in the run sampling-music.json, plays the fugue once it does without the organ keyboard, and with another sound, as its help says; written to build/InterimTests/sampling-music.png" * doctest::skip(SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  MusicianAtAnAlto musician("sampling-music.json");
  musician.type("Load the microcode and boot again", MICROCODE_CYCLES);
  musician.type("Start the Sampling Music System", SMALLTALK_CYCLES);
  musician.type("Do without the organ keyboard", ANSWER_CYCLES);
  musician.type("Read the fugue", FILIN_CYCLES);
  const std::vector<unsigned short> first = musician.play(THE_FUGUE);
  CHECK(loudnessOf(first) > 0);
  musician.station().writeScreen("sampling-music.png");
  musician.choose(ASIDE, ANSWER_CYCLES);
  CHECK(musician.isSilent());
  musician.type("Take the sound of a sine wave", EDITOR_CYCLES);
  CHECK(musician.play(THE_FUGUE) != first);
}

static void loadThePieceWithoutTheOrganKeyboard(MusicianAtAnAlto* musician) {
  musician->type("Load the microcode and boot again", MICROCODE_CYCLES);
  musician->type("Start Smalltalk-72 with the piece", SMALLTALK_CYCLES);
  musician->type("Do without the organ keyboard", ANSWER_CYCLES);
  musician->type("Leave all its keys up", ANSWER_CYCLES);
}

static void playsItsPieceFromTheDate(const std::string& piece) {
  MusicianAtAnAlto musician(piece + ".json");
  loadThePieceWithoutTheOrganKeyboard(&musician);
  CHECK(loudnessOf(musician.play(THE_PIECE)) > 0);
  musician.choose(ASIDE, ANSWER_CYCLES);
  CHECK(musician.isSilent());
  musician.station().writeScreen(piece + ".png");
}

TEST_CASE("The run chrisrock plays its piece from the date on, once it does without the organ keyboard, and RED stops it, as its help says; written to build/InterimTests/chrisrock.png" * doctest::skip(SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  playsItsPieceFromTheDate("chrisrock");
}

TEST_CASE("The run fbrand3 plays its piece from the date on, once it does without the organ keyboard, and RED stops it, as its help says; written to build/InterimTests/fbrand3.png" * doctest::skip(SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  playsItsPieceFromTheDate("fbrand3");
}

TEST_CASE("The run feasting plays its five voices past the 112 seconds at which the fourth one stopped the Alto, once its end is corrected, and RED stops them, as its help says; written to build/InterimTests/feasting.png" * doctest::skip(SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  MusicianAtAnAlto musician("feasting.json");
  loadThePieceWithoutTheOrganKeyboard(&musician);
  musician.type("Correct the end of the fourth voice", ANSWER_CYCLES);
  musician.play(THE_PIECE);
  musician.listen(LONG_PLAY_CYCLES);
  CHECK_FALSE(musician.isSilent());
  musician.choose(ASIDE, ANSWER_CYCLES);
  CHECK(musician.isSilent());
  CHECK(loudnessOf(musician.play(FEWER_VOICES)) > 0);
  musician.choose(ASIDE, ANSWER_CYCLES);
  musician.station().writeScreen("feasting.png");
}

static void playsItsPieceFromItsSnapshot(const std::string& piece) {
  MusicianAtAnAlto                  musician(piece + ".json", readySnapshotOf(piece));
  const std::vector<unsigned short> whole = musician.play(THE_PIECE);
  CHECK(loudnessOf(whole) > 0);
  musician.choose(ASIDE, ANSWER_CYCLES);
  CHECK(musician.isSilent());
  const std::vector<unsigned short> fewer = musician.play(FEWER_VOICES);
  CHECK(loudnessOf(fewer) > 0);
  CHECK(fewer != whole);
}

TEST_CASE("The run chrisrock opened from its snapshot only needs its last orders to play the piece, whole or with fewer voices, and RED stops it" * doctest::skip(withoutSnapshot(readySnapshotOf("chrisrock")))) {
  playsItsPieceFromItsSnapshot("chrisrock");
}

TEST_CASE("The run feasting opened from its snapshot only needs its last orders to play the piece, whole or with fewer voices, and RED stops it" * doctest::skip(withoutSnapshot(readySnapshotOf("feasting")))) {
  playsItsPieceFromItsSnapshot("feasting");
}

TEST_CASE("The run fbrand3 opened from its snapshot only needs its last orders to play the piece, whole or with fewer voices, and RED stops it" * doctest::skip(withoutSnapshot(readySnapshotOf("fbrand3")))) {
  playsItsPieceFromItsSnapshot("fbrand3");
}

TEST_CASE("The run twang opened from its snapshot only needs its last order to play the fugue, and RED stops it" * doctest::skip(withoutSnapshot(readySnapshotOf("twang")))) {
  MusicianAtAnAlto musician("twang.json", readySnapshotOf("twang"));
  CHECK(loudnessOf(musician.play(THE_FUGUE)) > 0);
  musician.choose(ASIDE, ANSWER_CYCLES);
  CHECK(musician.isSilent());
}

TEST_CASE("The run sampling-music opened from its snapshot only needs its last order to play the fugue, and RED stops it" * doctest::skip(withoutSnapshot(readySnapshotOf("sampling-music")))) {
  MusicianAtAnAlto musician("sampling-music.json", readySnapshotOf("sampling-music"));
  CHECK(loudnessOf(musician.play(THE_FUGUE)) > 0);
  musician.choose(ASIDE, ANSWER_CYCLES);
  CHECK(musician.isSilent());
}

TEST_CASE("The run score-editor opened from its snapshot plays the two voices of its song with a click on once, and writes another note with RED" * doctest::skip(withoutSnapshot(SONG))) {
  MusicianAtAnAlto  musician("score-editor.json", SONG);
  const std::string song = musician.station().ink(SCORE);
  musician.choose(ONCE, ANSWER_CYCLES);
  CHECK(loudnessOf(musician.samplesSince(0)) > LOUDEST_ONE_VOICE);
  musician.write({ FREE_NOTE });
  CHECK(musician.station().ink(SCORE) != song);
}

TEST_SUITE_END();
