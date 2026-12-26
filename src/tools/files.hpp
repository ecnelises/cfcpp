#pragma once
#include "base/project.hpp"

namespace cf {
class DiskProject final : public Project {
  struct File {
    std::optional<bool> present;
    std::optional<uint64_t> length;
    std::optional<string> contents;
    string prefix;
  };
  mutable std::map<fs::path, File> files;

public:
  bool contains(const fs::path &path) const override;
  string identity(const fs::path &path) const override;
  Result<uint64_t> size(const fs::path &path) const override;
  Result<string> read(const fs::path &path,
                      std::optional<size_t> count = {}) const override;
};
[[nodiscard]] Result<string> read_file(const fs::path &path);
[[nodiscard]] Result<void> write_file(const fs::path &path, string_view data);
bool same_path(const Project &project, const string &a, const string &b);
} // namespace cf
