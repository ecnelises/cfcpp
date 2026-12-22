#include "base/base.hpp"
#include <cerrno>
#include <cstring>
#include <fstream>
#include <iostream>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

namespace cf {
Json Loc::json() const {
  return {{"file", file}, {"line", line}, {"column", column}};
}
string Loc::str() const {
  return file + (line ? ":" + to_string(line) + ":" + to_string(column) : "");
}
Json Error::json() const {
  Json result = {{"severity", "error"},
                 {"code", code},
                 {"message", what()},
                 {"location", loc.json()}};
  if (!notes.empty()) {
    Json::Array items;
    for (auto &[where, message] : notes)
      items.emplace_back(
          Json{{"location", where.json()}, {"message", message}});
    result["notes"] = std::move(items);
  }
  return result;
}
Result<string> read_file(const fs::path &path) {
  std::ifstream f;
  if (path != "-") {
    f.open(path, std::ios::binary);
    if (!f)
      return failure("cannot open '" + path.string() +
                     "': " + std::strerror(errno));
  }
  std::istream &in = path == "-" ? std::cin : f;
  string bytes;
  char buf[65536];
  while (in.read(buf, sizeof(buf)) || in.gcount())
    bytes.append(buf, in.gcount());
  if (in.bad())
    return failure("cannot read '" + path.string() + "'");
  return bytes;
}
Result<Json> read_json(const fs::path &path) {
  return read_file(path).and_then([&](string contents) -> Result<Json> {
    try {
      return Json::parse(contents);
    } catch (const std::runtime_error &e) {
      return failure(path.string() + ": " + e.what(), "E.input");
    }
  });
}
Result<void> write_file(const fs::path &path, string_view bytes) {
  if (path == "-") {
    std::cout.write(bytes.data(), bytes.size()).flush();
    if (!std::cout)
      return failure("cannot write standard output");
    return {};
  }
  std::ofstream f(path, std::ios::binary);
  if (!f)
    return failure("cannot write '" + path.string() +
                   "': " + std::strerror(errno));
  f.write(bytes.data(), bytes.size());
  f.close();
  if (!f)
    return failure("error writing '" + path.string() + "'");
  return {};
}
Result<int> spawn(const vector<string> &args, bool verbose) {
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
  int rc =
      posix_spawnp(&child, argv[0], nullptr, nullptr, argv.data(), environ);
  if (rc)
    return failure("cannot run '" + args[0] + "': " + std::strerror(rc));
  int status;
  while (waitpid(child, &status, 0) < 0)
    if (errno != EINTR)
      return failure("cannot wait for '" + args[0] + "'");
  return WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
}
string hex_bytes(string_view bytes) {
  constexpr auto digits = "0123456789abcdef";
  string result;
  result.reserve(bytes.size() * 2);
  for (unsigned char c : bytes) {
    result += digits[c >> 4];
    result += digits[c & 15];
  }
  return result;
}
string unhex(string_view text) {
  if (text.size() % 2)
    fail("odd number of hex digits");
  auto decode = [](char c) -> int {
    if (c >= '0' && c <= '9')
      return c - '0';
    if (c >= 'a' && c <= 'f')
      return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
      return c - 'A' + 10;
    fail("invalid hex digit");
  };
  string result;
  result.reserve(text.size() / 2);
  for (size_t i = 0; i < text.size(); i += 2)
    result += char(decode(text[i]) * 16 + decode(text[i + 1]));
  return result;
}
uint64_t align_up(uint64_t v, uint64_t a) {
  if (!a || (a & (a - 1)) || v > UINT64_MAX - (a - 1))
    fail("invalid alignment or size");
  return (v + a - 1) & ~(a - 1);
}
string Target::name() const {
  if (arch == VM)
    return "vm";
  return string(arch == X64     ? "x86_64"
                : arch == ARM64 ? "aarch64"
                                : "riscv64") +
         "-" +
         (os == Linux    ? "linux"
          : os == Darwin ? "darwin"
                         : "windows");
}
string Target::symbol(string_view s) const {
  return (os == Darwin ? "_" : "") + string(s);
}
string Target::format() const {
  if (arch == VM)
    return "cfcpp.vm/1";
  return os == Linux ? "elf" : os == Darwin ? "mach-o" : "coff";
}
Result<Target> Target::parse(string name) {
  if (name == "cfcpp-vm" || name == "vm64")
    name = "vm";
  if (name.starts_with("arm64-"))
    name.replace(0, 6, "aarch64-");
  for (auto target : targets) {
    auto n = target.name();
    auto a = n.substr(0, n.find('-'));
    if (name == n)
      return target;
    if (target.os == Linux &&
        (name == n + "-gnu" || name == a + "-unknown-linux-gnu"))
      return target;
    if (target.os == Windows &&
        (name == n + "-gnu" || name == a + "-w64-mingw32" ||
         name == a + "-pc-windows-gnu"))
      return target;
    if (target.os == Darwin && name == a + "-apple-darwin")
      return target;
  }
  return failure("unsupported target '" + name + "'");
}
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
Result<Dialect> Dialect::parse(string_view s) {
  if (s == "future" || s == "c++future")
    return Dialect{26, true};
  if (s == "20" || s == "c++20")
    return Dialect{20};
  if (s == "23" || s == "c++23")
    return Dialect{23};
  if (s == "26" || s == "c++26" || s == "c++2c")
    return Dialect{26};
  return failure("unsupported language version '" + string(s) + "'");
}
} // namespace cf
