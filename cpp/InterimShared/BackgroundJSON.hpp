#ifndef BackgroundJSON_hpp
#define BackgroundJSON_hpp

#include "Background.hpp"
#include "FlatJSONObject.hpp"

#include <string>


class BackgroundJSON {
private:
  static const std::string COLOR;
  static const std::string IMAGE;
  static const std::string FIT;
  static const std::string CREDIT;
  static const std::string OURS;
  static const std::string RESTRICTED;
  static const std::string PARENT;

  static std::string color(const std::string& owner, const FlatJSONObject& object);

  static std::string image(const std::string& owner, const FlatJSONObject& object);

  static std::string fit(const std::string& owner, const FlatJSONObject& object);

  static std::string credit(const std::string& owner, const FlatJSONObject& object);

  static bool isImage(const std::string& path);

  static bool isIn(const std::string& folder, const std::string& path);

  static bool isFit(const std::string& text);

public:
  static Background read(const std::string& owner, const FlatJSONObject& object);

};


#endif
