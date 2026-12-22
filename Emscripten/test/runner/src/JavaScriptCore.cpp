#include "JavaScriptCore.hpp"

#include "ChildProcess.hpp"
#include "JSON.hpp"
#include "TemporaryFolder.hpp"

#include <cstdlib>


JavaScriptCore::JavaScriptCore(const std::string& executable) :
  _executable(executable)
{
}

JavaScriptCore JavaScriptCore::fromTheEnvironment() {
  const char* const executable = std::getenv("JSC_EXECUTABLE");
  return JavaScriptCore(executable == nullptr ? "jsc" : executable);
}

const std::string& JavaScriptCore::executable() const {
  return _executable;
}

bool JavaScriptCore::isAvailable() const {
  return ChildProcess::runs({ _executable, "-e", "0" });
}

std::vector<std::string> JavaScriptCore::syntaxErrors(const std::vector<std::string>& scripts) const {
  const TemporaryFolder    folder;
  std::vector<std::string> errors;
  for (size_t index = 0; index < scripts.size(); index++) {
    const std::string         file  = folder.write(std::to_string(index) + ".js", scripts[index]);
    const ChildProcess::Ended ended = ChildProcess::run({ _executable, "-e", "checkSyntax(" + JSON(file).stringify() + ")" });
    if (ended.status != 0) {
      errors.push_back(ended.output.substr(0, ended.output.find('\n')) + " in " + JSON(scripts[index].substr(0, SCRIPT_START_LENGTH)).stringify());
    }
  }
  return errors;
}
