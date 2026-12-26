#include "tools/files.hpp"
#include <cerrno>
#include <cstring>
#include <fstream>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

namespace cf {
// Compare both existing files (including hard links) and paths for
// outputs that do not yet exist.
bool same_path(const Project &project, const string &a, const string &b) {
  if (a.empty() || b.empty())
    return false;
  if (a == "-" || b == "-")
    return a == b;
  std::error_code ec;
  if (fs::equivalent(a, b, ec))
    return true;
  auto x = project.identity(fs::absolute(a));
  auto y = project.identity(fs::absolute(b));
#ifdef _WIN32
  return CompareStringOrdinal(fs::path(x).c_str(), -1, fs::path(y).c_str(), -1,
                              TRUE) == CSTR_EQUAL;
#else
  return x == y;
#endif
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

bool DiskProject::contains(const fs::path &path) const {
  auto &file = files[path];
  if (!file.present) {
    std::error_code ec;
    file.present = fs::is_regular_file(path, ec);
  }
  return *file.present;
}
string DiskProject::identity(const fs::path &path) const {
  return fs::weakly_canonical(path).string();
}
Result<uint64_t> DiskProject::size(const fs::path &path) const {
  auto &file = files[path];
  if (!file.length) {
    std::error_code ec;
    auto n = fs::file_size(path, ec);
    if (ec || !std::ifstream(path, std::ios::binary))
      return failure("cannot open '" + path.string() + "'");
    file.length = n;
  }
  return *file.length;
}
Result<string> DiskProject::read(const fs::path &path,
                                 std::optional<size_t> count) const {
  auto &file = files[path];
  if (!file.contents && count) {
    if (*count > file.prefix.size()) {
      std::ifstream in(path, std::ios::binary);
      string bytes(*count, 0);
      if (!in.read(bytes.data(), *count) || !bytes.starts_with(file.prefix))
        return failure("embedded resource changed during translation");
      file.prefix = std::move(bytes);
    }
    return file.prefix.substr(0, *count);
  }
  if (!file.contents) {
    auto bytes = read_file(path);
    if (!bytes)
      return bytes;
    if ((file.length && *file.length != bytes->size()) ||
        !bytes->starts_with(file.prefix))
      return failure("input changed during translation: " + path.string());
    file.length = bytes->size();
    file.contents = std::move(*bytes);
  }
  if (count && *count > file.contents->size())
    return failure("short read from '" + path.string() + "'");
  return file.contents->substr(0, count.value_or(string::npos));
}
} // namespace cf
