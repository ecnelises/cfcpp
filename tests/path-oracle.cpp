// Compare lexical operations without opening any of the input paths.
#include <cstdio>
#include <filesystem>
#include <string>

using Path = std::filesystem::path;

static void emit(const Path &p) {
  auto text = p.generic_string();
  std::printf("%s|", text.c_str());
}

// Compare native spellings for mutations. The host library can cache a
// different component boundary for a root containing repeated slashes.
// Check generic conversion independently on the reconstructed pathname.
static void mutation(const Path &p) {
  std::printf("%s|", p.native().c_str());
  emit(Path(p.native()));
}

static void inspect(const Path &p, const Path &base) {
  emit(p);
  emit(p.root_name());
  emit(p.root_directory());
  emit(p.root_path());
  emit(p.relative_path());
  emit(p.parent_path());
  emit(p.filename());
  emit(p.stem());
  emit(p.extension());
  emit(p.lexically_normal());
  emit(p.lexically_relative(base));
  emit(p.lexically_proximate(base));
  mutation(p / base);
  mutation(Path(p).remove_filename());
  mutation(Path(p).replace_filename(base));
  mutation(Path(p).replace_extension("dat"));
  int order = p.compare(base);
  std::printf("%d|%d%d%d%d%d%d%d%d%d%d%d|", (order > 0) - (order < 0),
              int(p.empty()), int(p.has_root_name()),
              int(p.has_root_directory()), int(p.has_root_path()),
              int(p.has_relative_path()), int(p.has_parent_path()),
              int(p.has_filename()), int(p.has_stem()), int(p.has_extension()),
              int(p.is_absolute()), int(p.is_relative()));
  for (const auto &item : p)
    emit(item);
  std::putchar('#');
  for (auto i = p.end(); i != p.begin();)
    emit(*--i);
  std::putchar('\n');
}

int main() {
  char line[512];
  while (std::fgets(line, 512, stdin)) {
    std::string s(line);
    if (s.empty() || s.back() != '\n')
      return 1;
    s.pop_back();
    auto split = s.find('|');
    if (split == std::string::npos)
      return 2;
    inspect(s.substr(0, split), s.substr(split + 1));
  }
}
