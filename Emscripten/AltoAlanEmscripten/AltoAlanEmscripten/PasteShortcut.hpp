#ifndef PasteShortcut_hpp
#define PasteShortcut_hpp

#include <string>


class PasteShortcut {
private:
  const bool _apple;

public:
  explicit PasteShortcut(bool apple);

  static bool isApplePlatform(const std::string& platform);

  bool isPaste(const std::string& key, bool ctrlKey, bool metaKey) const;

};


#endif
