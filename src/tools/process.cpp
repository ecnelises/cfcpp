#include "tools/process.hpp"
#include <cerrno>
#include <cstring>
#include <iostream>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#ifdef __APPLE__
#include <crt_externs.h>
#else
// POSIX exposes environ to an application that declares it. Some libc
// headers only provide this declaration in their extension modes.
extern "C" char **environ;
#endif

namespace cf {
Target Target::host() {
#if defined(__aarch64__) && defined(__APPLE__)
  return {ARM64, Darwin};
#elif defined(__aarch64__)
  return {ARM64, Linux};
#elif defined(__riscv)
  return {RV64, Linux};
#else
  return {X64, Linux};
#endif
}
Result<int> spawn(const vector<string> &args, bool verbose,
                  string_view omit_env) {
  if (args.empty())
    return failure("empty command");
  vector<char *> argv;
  for (auto &arg : args) {
    if (arg.contains('\0'))
      return failure("NUL byte in command argument");
    argv.push_back(const_cast<char *>(arg.c_str()));
    if (verbose)
      std::cerr << quote(arg) << ' ';
  }
  if (verbose)
    std::cerr << '\n';
  argv.push_back(nullptr);
  pid_t child;
#ifdef __APPLE__
  auto env = *_NSGetEnviron();
#else
  auto env = environ;
#endif
  vector<char *> filtered;
  if (!omit_env.empty()) {
    string prefix = string(omit_env) + "=";
    for (auto p = env; *p; ++p)
      if (!string_view(*p).starts_with(prefix))
        filtered.push_back(*p);
    filtered.push_back(nullptr);
    env = filtered.data();
  }
  int rc = posix_spawnp(&child, argv[0], nullptr, nullptr, argv.data(), env);
  if (rc)
    return failure("cannot run '" + args[0] + "': " + std::strerror(rc));
  int status;
  while (waitpid(child, &status, 0) < 0)
    if (errno != EINTR)
      return failure("cannot wait for '" + args[0] + "'");
  return WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
}
} // namespace cf
