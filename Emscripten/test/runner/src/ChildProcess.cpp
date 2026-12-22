#include "ChildProcess.hpp"

#include "Waiting.hpp"

#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cstdlib>
#include <cstring>
#include <stdexcept>

extern char** environ;


ChildProcess::ChildProcess(const Command& command, const Environment& more) :
  _pid(NOT_STARTED),
  _output(NOT_STARTED)
{
  int pipeEnds[2];
  if (pipe(pipeEnds) != 0) {
    throw std::runtime_error("cannot make a pipe for " + command[0]);
  }
  _pid = spawn(command, more, pipeEnds[1], false);
  ::close(pipeEnds[1]);
  _output = pipeEnds[0];
  if (_pid == NOT_STARTED) {
    throw std::runtime_error("cannot start " + command[0]);
  }
}

ChildProcess::~ChildProcess() {
  if (_pid != NOT_STARTED) {
    stop();
  }
  if (_output != NOT_STARTED) {
    ::close(_output);
  }
}

bool ChildProcess::hasEnded() const {
  siginfo_t ended = {};
  return waitid(P_PID, static_cast<id_t>(_pid), &ended, WEXITED | WNOHANG | WNOWAIT) == 0 && ended.si_pid == _pid;
}

void ChildProcess::stop() const {
  const pid_t itsGroup = -_pid;
  kill(itsGroup, SIGTERM);
  Waiting::until([this]() { return hasEnded(); }, STOP_TIMEOUT_MILLIS);
  kill(itsGroup, SIGKILL);
  waitpid(_pid, nullptr, 0);
}

bool ChildProcess::isSetIn(const Environment& more, const std::string& variable) {
  for (const auto& set : more) {
    if (variable.compare(0, set.first.size() + 1, set.first + "=") == 0) {
      return true;
    }
  }
  return false;
}

pid_t ChildProcess::spawn(const Command& command, const Environment& more, int output, bool errorToo) {
  std::vector<std::string> environment;
  for (char** variable = environ; *variable != nullptr; variable++) {
    if (!isSetIn(more, *variable)) {
      environment.push_back(*variable);
    }
  }
  for (const auto& variable : more) {
    environment.push_back(variable.first + "=" + variable.second);
  }
  std::vector<char*> arguments;
  for (const std::string& argument : command) {
    arguments.push_back(const_cast<char*>(argument.c_str()));
  }
  arguments.push_back(nullptr);
  std::vector<char*> variables;
  for (const std::string& variable : environment) {
    variables.push_back(const_cast<char*>(variable.c_str()));
  }
  variables.push_back(nullptr);
  posix_spawn_file_actions_t actions;
  posix_spawn_file_actions_init(&actions);
  posix_spawn_file_actions_addopen(&actions, STDIN_FILENO, "/dev/null", O_RDONLY, 0);
  posix_spawn_file_actions_adddup2(&actions, output, STDOUT_FILENO);
  if (errorToo) {
    posix_spawn_file_actions_adddup2(&actions, output, STDERR_FILENO);
  }
  else {
    posix_spawn_file_actions_addopen(&actions, STDERR_FILENO, "/dev/null", O_WRONLY, 0);
  }
  posix_spawnattr_t attributes;
  posix_spawnattr_init(&attributes);
  posix_spawnattr_setflags(&attributes, POSIX_SPAWN_SETPGROUP);
  posix_spawnattr_setpgroup(&attributes, 0);
  pid_t     pid    = NOT_STARTED;
  const int failed = posix_spawnp(&pid, arguments[0], &actions, &attributes, arguments.data(), variables.data());
  posix_spawnattr_destroy(&attributes);
  posix_spawn_file_actions_destroy(&actions);
  return failed == 0 ? pid : NOT_STARTED;
}

std::string ChildProcess::readLine() {
  size_t end = _read.find('\n');
  char   chunk[256];
  while (end == std::string::npos) {
    const ssize_t count = ::read(_output, chunk, sizeof chunk);
    if (count <= 0) {
      break;
    }
    _read.append(chunk, static_cast<size_t>(count));
    end = _read.find('\n');
  }
  const std::string line = _read.substr(0, end);
  _read.erase(0, end == std::string::npos ? _read.size() : end + 1);
  return line;
}

ChildProcess::Ended ChildProcess::run(const Command& command) {
  int pipeEnds[2];
  if (pipe(pipeEnds) != 0) {
    return Ended{ NOT_STARTED, "" };
  }
  const pid_t pid = spawn(command, {}, pipeEnds[1], true);
  ::close(pipeEnds[1]);
  std::string output;
  char        chunk[4096];
  for (ssize_t count = ::read(pipeEnds[0], chunk, sizeof chunk); count > 0; count = ::read(pipeEnds[0], chunk, sizeof chunk)) {
    output.append(chunk, static_cast<size_t>(count));
  }
  ::close(pipeEnds[0]);
  int status = 0;
  if (pid == NOT_STARTED || waitpid(pid, &status, 0) != pid || !WIFEXITED(status)) {
    return Ended{ NOT_STARTED, output };
  }
  return Ended{ WEXITSTATUS(status), output };
}

bool ChildProcess::runs(const Command& command) {
  return run(command).status == 0;
}
