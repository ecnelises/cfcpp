/* cf-test
purpose = "A Windows root-directory separator run is one component and retains its native spelling until normalization."
clauses = ["fs.path.generic", "fs.path.decompose", "fs.path.itr", "fs.path.gen"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>

using Path = std::filesystem::path;
int main() {
#ifdef _WIN32
  Path p(LR"(C:\\/folder\..)");
  if (p.root_directory().native() != LR"(\\/)" ||
      p.root_path().native() != LR"(C:\\/)" || p.relative_path() != "folder/..")
    return 1;
  auto i = p.begin();
  if (*i != "C:" || (++i)->native() != LR"(\\/)" || *++i != "folder" ||
      (--i)->native() != LR"(\\/)")
    return 2;
  if (p.lexically_normal().native() != L"C:\\")
    return 3;
  Path x(LR"(\\?\C:\tree\a\log)");
  Path y(LR"(\\?\C:\tree\b)");
  if (x.lexically_relative(y).native() != LR"(..\a\log)" ||
      y.lexically_relative(y) != ".")
    return 4;
  if (!x.lexically_relative(LR"(\\?\D:\tree\b)").empty() ||
      !x.lexically_relative(LR"(C:\tree\b)").empty() ||
      !Path(LR"(\\?\C:\tree\D:sub)").lexically_relative(y).empty())
    return 5;
  Path nt(LR"(\??\C:\dir)");
  Path repeated(LR"(\??\\C:\dir)");
  if (nt.root_name().native() != LR"(\??)" || !nt.is_absolute() ||
      repeated.has_root_name() || repeated.is_absolute() ||
      repeated.relative_path().native() != LR"(??\\C:\dir)")
    return 8;
#else
  Path p("///folder/..");
  if (p.has_root_name() || !p.has_root_directory() || p.relative_path() != "folder/..")
    return 6;
  auto i = p.begin();
  if (p.lexically_normal().native() != "/" || *++i != "folder")
    return 7;
#endif
  return 42;
}
