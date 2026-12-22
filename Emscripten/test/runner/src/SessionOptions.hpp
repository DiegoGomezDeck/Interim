#ifndef SessionOptions_hpp
#define SessionOptions_hpp

#include <string>


class SessionOptions {
private:
  std::string _downloadFolder;
  std::string _pageLoadStrategy;

public:
  SessionOptions(const std::string& downloadFolder, const std::string& pageLoadStrategy);

  const std::string& downloadFolder() const;

  const std::string& pageLoadStrategy() const;

};


#endif
