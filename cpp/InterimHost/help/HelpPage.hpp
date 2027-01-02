#ifndef HelpPage_hpp
#define HelpPage_hpp

#include "NamedSnapshot.hpp"
#include "Room.hpp"
#include "RunFolder.hpp"
#include "credits/Origin.hpp"
#include "help/HelpText.hpp"
#include "help/HelpTurns.hpp"
#include "help/SnapshotNotes.hpp"

#include <string>
#include <vector>


class HelpPage {
private:
  static const std::string HEAD;
  static const std::string TAIL;
  static const std::string ENCYCLOPEDIA_HEAD;
  static const std::string ENCYCLOPEDIA_TAIL;
  static const std::string USING_INTERIM;
  static const std::string ABOUT;
  static const std::string ABOUT_INTERIM;
  static const std::string ENCYCLOPEDIA;
  static const std::string TEXT_EXTENSION;

  const RunFolder* const _help;
  const std::string      _snapshotFile;

  std::string fragmentOf(const Room& room, const std::string& demo) const;

  std::string descriptionIn(const std::string& demo) const;

  std::string fileOf(const std::string& demo) const;

  std::string pageOf(const std::string& name) const;

  static std::string missingCommandsOf(const Room& room, int machine, const std::string& told);

  std::string withItsSections(const std::string& fragment) const;

  HelpText wholeTextOf(const std::string& fragment) const;

  static std::string helpOfItsJSON(const Room& room);

  static std::string helpOf(const NamedSnapshot& snapshot);

  static std::string paragraphOf(const SnapshotNotes& notes);

  static std::string paragraphOf(const std::string& marked);

  static std::string originsOf(const Room& room);

  static std::string itemOf(const Origin& origin);

  static std::vector<std::string> labelsOf(const Room& room);

public:
  explicit HelpPage(const RunFolder* help);

  HelpPage(const RunFolder* help, const std::string& snapshotFile);

  std::string of(const Room& room, const std::string& demo) const;

  std::string of(const Room& room, const std::string& demo, const NamedSnapshot& snapshot, const SnapshotNotes& notes) const;

  std::string descriptionOf(const Room& room, const std::string& demo) const;

  HelpTurns turnsOf(const Room& room, const std::string& demo) const;

  std::string stepsOf(const Room& room, const std::string& demo, int turn) const;

  std::string moreCommandsOf(const Room& room, const std::string& demo, int machine) const;

  std::string usingInterim() const;

  std::string aboutInterim() const;

  std::string about() const;

  std::string encyclopedia() const;

  std::string entry(const std::string& name) const;

};


#endif
