#include "tools/process.hpp"
#include <cerrno>
#include <cstring>
#include <iostream>
#ifdef _WIN32
#include <cwchar>
#include <memory>
#include <windows.h>
#else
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
#endif

namespace cf {
Target Target::host() {
#if defined(_WIN32) && (defined(_M_ARM64) || defined(__aarch64__))
  return {ARM64, Windows};
#elif defined(_WIN32)
  return {X64, Windows};
#elif defined(__aarch64__) && defined(__APPLE__)
  return {ARM64, Darwin};
#elif defined(__aarch64__)
  return {ARM64, Linux};
#elif defined(__riscv)
  return {RV64, Linux};
#else
  return {X64, Linux};
#endif
}
#ifdef _WIN32
namespace {
// CreateProcess receives one string. Quote each argument for the CRT,
// doubling backslashes only before a literal or closing quote.
void append_argument(std::wstring &line, const std::wstring &arg) {
  if (!line.empty())
    line += L' ';
  line += L'"';
  size_t slashes = 0;
  for (auto ch : arg) {
    if (ch == L'\\') {
      ++slashes;
      continue;
    }
    line.append(ch == L'"' ? 2 * slashes + 1 : slashes, L'\\');
    slashes = 0;
    line += ch;
  }
  line.append(2 * slashes, L'\\');
  line += L'"';
}

Result<int> windows_spawn(const vector<string> &args, string_view omit_env) {
  std::wstring line;
  for (auto &arg : args)
    append_argument(line, fs::path(arg).wstring());
  vector<wchar_t> env;
  if (!omit_env.empty()) {
    auto prefix = fs::path(omit_env).wstring() + L"=";
    std::unique_ptr<wchar_t, decltype(&FreeEnvironmentStringsW)> block(
        GetEnvironmentStringsW(), FreeEnvironmentStringsW);
    if (!block)
      return failure("cannot read process environment");
    for (auto p = block.get(); *p;) {
      auto end = p + std::wcslen(p) + 1;
      if (_wcsnicmp(p, prefix.c_str(), prefix.size()) != 0)
        env.insert(env.end(), p, end);
      p = end;
    }
    if (env.empty())
      env.push_back(0);
    env.push_back(0);
  }
  STARTUPINFOW startup{};
  startup.cb = sizeof(startup);
  PROCESS_INFORMATION child{};
  if (!CreateProcessW(nullptr, line.data(), nullptr, nullptr, TRUE,
                      CREATE_UNICODE_ENVIRONMENT,
                      env.empty() ? nullptr : env.data(), nullptr, &startup,
                      &child)) {
    std::error_code ec(GetLastError(), std::system_category());
    return failure("cannot run '" + args.front() + "': " + ec.message());
  }
  CloseHandle(child.hThread);
  DWORD code;
  bool ok = WaitForSingleObject(child.hProcess, INFINITE) == WAIT_OBJECT_0 &&
            GetExitCodeProcess(child.hProcess, &code);
  CloseHandle(child.hProcess);
  if (!ok)
    return failure("cannot wait for '" + args.front() + "'");
  return int(code);
}
} // namespace
#endif
Result<int> spawn(const vector<string> &args, bool verbose,
                  string_view omit_env) {
  if (args.empty())
    return failure("empty command");
  for (auto &arg : args) {
    if (arg.contains('\0'))
      return failure("NUL byte in command argument");
    if (verbose)
      std::cerr << quote(arg) << ' ';
  }
  if (verbose)
    std::cerr << '\n';
#ifdef _WIN32
  return windows_spawn(args, omit_env);
#else
  vector<char *> argv;
  for (auto &arg : args)
    argv.push_back(const_cast<char *>(arg.c_str()));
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
#endif
}
} // namespace cf
