#ifndef Resources_hpp
#define Resources_hpp

#include <string>
#include <vector>


class Resources {
public:
  static const std::vector<std::string> ALTO_II_PROMS;
  static const std::vector<std::string> DISPATCH_PROMS;
  static const std::vector<std::string> ALTO_I_PROMS;
  static const std::string              ROM_FOLDER;
  static const std::string              XMSMALL;
  static const std::string              GAMES;
  static const std::string              MUSIC;
  static const std::string              MASTSTLK;
  static const std::string              SPRUCE_SERVER;
  static const std::string              SPRUCE_SERVER_T300;

private:
  const std::string _folder;

  std::vector<std::string> promFiles() const;

  bool hasTheAltoIIPROMs() const;

  static bool exists(const std::string& file);

  static std::vector<std::string> altoIPROMs();

public:
  explicit Resources(const std::string& folder);

  const std::string& folder() const;

  std::string file(const std::string& relative) const;

  bool has(const std::string& relative) const;

  bool bootXMSMALL() const;

  bool bootTheAltoI() const;

  bool runSpruce() const;

  std::vector<std::string> unitTestFiles() const;

};


#endif
