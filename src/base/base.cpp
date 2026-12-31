#include "base/base.hpp"

namespace cf {
Json Loc::json() const {
  Json data{{"file", file.str()}, {"line", line}, {"column", column}};
  if (site)
    data["site_id"] = site;
  return data;
}
string Loc::str() const {
  return file.str() +
         (line ? ":" + to_string(line) + ":" + to_string(column) : "");
}
Json Error::json() const {
  Json result = {{"severity", "error"},
                 {"code", code},
                 {"message", what()},
                 {"location", loc.json()}};
  if (code.starts_with("E.odr.ifndr."))
    result["behavior"] = "ill-formed-no-diagnostic-required";
  if (!notes.empty()) {
    Json::Array items;
    for (auto &[where, message] : notes)
      items.emplace_back(
          Json{{"location", where.json()}, {"message", message}});
    result["notes"] = std::move(items);
  }
  return result;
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
  if (arch == Wasm64)
    return "wasm64";
  if (arch == VM)
    return "vm";
  if (windows_x64())
    return abi == MSVC ? "x86_64-windows-msvc" : "x86_64-windows-gnu";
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
  if (arch == Wasm64)
    return "wasm";
  if (arch == VM)
    return "cfcpp.vm/1";
  return os == Linux ? "elf" : os == Darwin ? "mach-o" : "coff";
}
Result<Target> Target::parse(string name) {
  if (name == "x86_64-windows")
    return failure("ambiguous target 'x86_64-windows': choose "
                   "'x86_64-windows-gnu' or 'x86_64-windows-msvc'",
                   "E.driver.target.abi");
  if (name == "wasm64-unknown-unknown")
    name = "wasm64";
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
    if (target.abi == MSVC && name == a + "-pc-windows-msvc")
      return target;
    if (target.os == Windows && target.abi == Default &&
        (name == a + "-windows-gnu" || name == a + "-w64-mingw32" ||
         name == a + "-w64-windows-gnu" || name == a + "-pc-windows-gnu"))
      return target;
    if (target.os == Darwin && name == a + "-apple-darwin")
      return target;
  }
  return failure("unsupported target '" + name + "'");
}
Result<Dialect> Dialect::parse(string_view s) {
  if (s == "future" || s == "c++future")
    return Dialect{26, true};
  if (s == "20" || s == "c++20" || s == "c++2a")
    return Dialect{20};
  if (s == "23" || s == "c++23" || s == "c++2b")
    return Dialect{23};
  if (s == "26" || s == "c++26" || s == "c++2c")
    return Dialect{26};
  return failure("unsupported language version '" + string(s) + "'");
}
} // namespace cf
