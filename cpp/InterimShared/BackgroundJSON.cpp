#include "BackgroundJSON.hpp"

#include "BackgroundColor.hpp"

#include <stdexcept>


const std::string BackgroundJSON::COLOR      = "backgroundColor";
const std::string BackgroundJSON::IMAGE      = "backgroundImage";
const std::string BackgroundJSON::FIT        = "backgroundFit";
const std::string BackgroundJSON::CREDIT     = "backgroundCredit";
const std::string BackgroundJSON::OURS       = "backgrounds/";
const std::string BackgroundJSON::RESTRICTED = "restricted/";
const std::string BackgroundJSON::PARENT     = "..";

Background BackgroundJSON::read(const std::string& owner, const FlatJSONObject& object) {
  return Background(color(owner, object), image(owner, object), fit(owner, object), credit(owner, object));
}

std::string BackgroundJSON::color(const std::string& owner, const FlatJSONObject& object) {
  if (!object.has(COLOR)) {
    return BackgroundColor::BLACK;
  }
  if (!object.hasText(COLOR) || !BackgroundColor::isBackgroundColor(object.text(COLOR))) {
    throw std::invalid_argument(owner + " says " + COLOR + " " + BackgroundColor::complaintAbout(object.said(COLOR)));
  }
  return object.text(COLOR);
}

std::string BackgroundJSON::image(const std::string& owner, const FlatJSONObject& object) {
  if (!object.has(IMAGE)) {
    return "";
  }
  if (!object.hasText(IMAGE) || !isImage(object.text(IMAGE))) {
    throw std::invalid_argument(owner + " says " + IMAGE + " " + object.said(IMAGE) + ": it is the path of an image in " + OURS + " or in " + RESTRICTED);
  }
  return object.text(IMAGE);
}

std::string BackgroundJSON::fit(const std::string& owner, const FlatJSONObject& object) {
  if (!object.has(FIT)) {
    return Background::FILL;
  }
  if (!object.hasText(FIT) || !isFit(object.text(FIT))) {
    throw std::invalid_argument(owner + " says " + FIT + " " + object.said(FIT) + ": it is \"" + Background::FILL + "\", \"" + Background::FIT + "\" or \"" + Background::TILE + "\"");
  }
  return object.text(FIT);
}

std::string BackgroundJSON::credit(const std::string& owner, const FlatJSONObject& object) {
  if (!object.has(CREDIT)) {
    return "";
  }
  if (!object.hasText(CREDIT)) {
    throw std::invalid_argument(owner + " says " + CREDIT + " " + object.said(CREDIT) + ": it is a text, whose the image is");
  }
  return object.text(CREDIT);
}

bool BackgroundJSON::isImage(const std::string& path) {
  return (isIn(OURS, path) || isIn(RESTRICTED, path)) && path.find(PARENT) == std::string::npos;
}

bool BackgroundJSON::isIn(const std::string& folder, const std::string& path) {
  return path.size() > folder.size() && path.substr(0, folder.size()) == folder;
}

bool BackgroundJSON::isFit(const std::string& text) {
  return text == Background::FILL || text == Background::FIT || text == Background::TILE;
}
