#pragma once
#include "base/base.hpp"
#include <map>
#include <optional>

namespace cf {
// Compiler inputs only. A provider lives for the entire translation, including
// header imports, implicit runtime definitions and module image reads.
class Project {
public:
  virtual ~Project() = default;
  virtual bool contains(const fs::path &path) const = 0;
  virtual string identity(const fs::path &path) const = 0;
  virtual Result<uint64_t> size(const fs::path &path) const = 0;
  // An explicit count requests exactly that prefix, even for sparse embeds.
  virtual Result<string> read(const fs::path &path,
                              std::optional<size_t> count = {}) const = 0;
  Result<Json> json(const fs::path &path) const;
};

class MemoryProject final : public Project {
public:
  using Files = std::map<string, string, std::less<>>;
  explicit MemoryProject(Files sources);
  bool contains(const fs::path &path) const override;
  string identity(const fs::path &path) const override;
  Result<uint64_t> size(const fs::path &path) const override;
  Result<string> read(const fs::path &path,
                      std::optional<size_t> count = {}) const override;

private:
  Files files;
  Result<const string *> lookup(const fs::path &path) const;
};
} // namespace cf
