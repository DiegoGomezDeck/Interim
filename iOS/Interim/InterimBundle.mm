#import "InterimBundle.hpp"

#import <Foundation/Foundation.h>


std::string InterimBundle::rootFolder() {
  return NSBundle.mainBundle.resourcePath.fileSystemRepresentation;
}

std::string InterimBundle::folder(const std::string& name) {
  return rootFolder() + "/" + name;
}

std::string InterimBundle::promFolder() {
  return folder("proms");
}

InstalledPROMs InterimBundle::installedPROMs() {
  return InstalledPROMs(rootFolder(), promFolder());
}

std::string InterimBundle::runFolder() {
  return folder("runs");
}

std::string InterimBundle::roomFolder() {
  return folder("rooms");
}

std::string InterimBundle::helpFolder() {
  return folder("help");
}

std::string InterimBundle::restrictedFolder() {
  return folder("restricted");
}
