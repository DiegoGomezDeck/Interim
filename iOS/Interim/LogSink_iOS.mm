#import "LogSink_iOS.hpp"

#include <os/log.h>


void LogSink_iOS::write(const std::string& line) {
  os_log(OS_LOG_DEFAULT, "%{public}s", line.c_str());
}
