#include "base/project.hpp"

namespace cf {
Result<Json> Project::json(const fs::path &path) const {
  return read(path).and_then([&](string contents) -> Result<Json> {
    try {
      return Json::parse(contents);
    } catch (const std::runtime_error &e) {
      return failure(path.string() + ": " + e.what(), "E.input");
    }
  });
}

MemoryProject::MemoryProject(Files sources) {
  for (auto &[name, bytes] : sources) {
    auto key = identity(name);
    if (key.empty() || !files.emplace(key, std::move(bytes)).second)
      fail({}, "invalid or duplicate project path '" + name + "'",
           "E.project.path");
  }
}
string MemoryProject::identity(const fs::path &path) const {
  auto name = path.lexically_normal();
  if (name.has_root_path() || !name.has_filename() || name == "." ||
      *name.begin() == ".." || name.string().contains('\0'))
    return {};
  return name.generic_string();
}
bool MemoryProject::contains(const fs::path &path) const {
  return files.contains(identity(path));
}
Result<const string *> MemoryProject::lookup(const fs::path &path) const {
  auto key = identity(path);
  if (key.empty())
    return failure("outside project: '" + path.string() + "'",
                   "E.project.path");
  auto it = files.find(key);
  if (it == files.end())
    return failure("cannot open '" + path.string() + "': no such project file");
  return &it->second;
}
Result<uint64_t> MemoryProject::size(const fs::path &path) const {
  return lookup(path).transform(
      [](const string *s) -> uint64_t { return s->size(); });
}
Result<string> MemoryProject::read(const fs::path &path,
                                   std::optional<size_t> count) const {
  auto file = lookup(path);
  if (!file)
    return std::unexpected(std::move(file).error());
  if (count && *count > (*file)->size())
    return failure("short read from '" + path.string() + "'");
  return (*file)->substr(0, count.value_or(string::npos));
}
} // namespace cf
