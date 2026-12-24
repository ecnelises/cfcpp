#pragma once
#include "base/json.hpp"
#include <expected>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace cf {
namespace fs = std::filesystem;
using std::string;
using std::string_view;
using std::to_string;
using std::vector;
struct Loc {
  string file;
  int line = 0;
  int column = 0;
  Json json() const;
  string str() const;
  explicit operator bool() const { return !file.empty(); }
};

struct Error : std::runtime_error {
  Loc loc;
  string code;
  vector<std::pair<Loc, string>> notes;
  Error(Loc loc, string message, string code)
      : std::runtime_error(std::move(message)), loc(std::move(loc)),
        code(std::move(code)) {}
  Json json() const;
};
template <class T> using Result = std::expected<T, Error>;
[[nodiscard]] inline auto failure(string message, string code = "E.driver",
                                  Loc location = {}) {
  return std::unexpected(
      Error{std::move(location), std::move(message), std::move(code)});
}

// At a recursive parsing boundary a missing mandatory input terminates this
// translation unit. Preserve its diagnostic, including all source notes.
template <class T> T require_input(Result<T> result) {
  if (!result)
    throw std::move(result).error();
  return *std::move(result);
}

[[noreturn]] inline void fail(Loc loc, string message,
                              string code = "E.frontend") {
  throw Error(std::move(loc), std::move(message), std::move(code));
}
[[noreturn]] inline void fail(string message) {
  fail({}, std::move(message), "E.driver");
}
[[nodiscard]] Result<string> read_file(const fs::path &path);
[[nodiscard]] Result<Json> read_json(const fs::path &path);
[[nodiscard]] Result<void> write_file(const fs::path &path, string_view data);
[[nodiscard]] Result<int> spawn(const vector<string> &args,
                                bool verbose = false);
string hex_bytes(string_view bytes);
string unhex(string_view text);
uint64_t align_up(uint64_t value, uint64_t align);
struct Target {
  enum Arch { X64, ARM64, RV64, VM } arch;
  enum OS { Linux, Darwin, Windows, Virtual } os;
  string name() const;
  string symbol(string_view s) const;
  string format() const;
  int long_size() const { return os == Windows ? 4 : 8; }
  int wchar_size() const { return os == Windows ? 2 : 4; }
  bool unsigned_char() const { return os == Linux && arch != X64; }
  bool unsigned_wchar() const {
    return os == Windows || (os == Linux && arch == ARM64);
  }
  int va_list_size() const {
    if (os == Linux && arch == X64)
      return 24;
    if (os == Linux && arch == ARM64)
      return 32;
    return 8;
  }
  [[nodiscard]] static Result<Target> parse(string name);
  static Target host();
  bool operator==(const Target &) const = default;
};
inline constexpr Target targets[] = {
    {Target::X64, Target::Linux},   {Target::ARM64, Target::Linux},
    {Target::RV64, Target::Linux},  {Target::ARM64, Target::Darwin},
    {Target::X64, Target::Windows}, {Target::ARM64, Target::Windows},
    {Target::VM, Target::Virtual}};
struct Dialect {
  int year = 23;
  bool future = false;
  vector<string> proposals;
  int macro() const {
    return year == 20 ? 202002 : year == 23 ? 202302 : 202603;
  }
  string draft() const {
    return year == 20 ? "n4861" : year == 23 ? "n4950" : "n5050";
  }
  string base() const { return "c++" + to_string(year); }
  string name() const { return future ? "future" : base(); }
  bool operator==(const Dialect &) const = default;
  [[nodiscard]] static Result<Dialect> parse(string_view name);
  [[nodiscard]] static Result<Dialect> from_ir(const Json &module);
  static Json available();
  [[nodiscard]] Result<void> enable(string paper);
  bool enabled(string_view paper) const;
  Json describe(Json info) const;
};
} // namespace cf
