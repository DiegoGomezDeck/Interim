#import "InterimBundle.hpp"

#import <Foundation/Foundation.h>


std::string InterimBundle::folder(const std::string& name) {
  return std::string(NSBundle.mainBundle.resourcePath.fileSystemRepresentation) + "/" + name;
}

std::string InterimBundle::promFolder() {
  return folder("proms");
}

std::string InterimBundle::runFolder() {
  return folder("runs");
}

std::string InterimBundle::roomFolder() {
  return folder("rooms");
}

std::string InterimBundle::restrictedFolder() {
  return folder("restricted");
}
