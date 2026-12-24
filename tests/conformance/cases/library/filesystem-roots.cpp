/* cf-test
purpose = "Apply target-specific root names and preferred separators when joining paths."
clauses = ["fs.path.generic", "fs.path.append", "fs.path.query", "fs.path.gen"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
using P = std::filesystem::path;
int main() {
#ifdef _WIN32
  static_assert(std::is_same_v<P::value_type, wchar_t>);
  static_assert(P::preferred_separator == L'\\');
  P p("C:foo");
  if (p.root_name() != "C:" || p.is_absolute() || p.has_root_directory())
    return 1;
  if ((p / "C:bar").native() != L"C:foo\\bar")
    return 2;
  if ((p / "D:bar") != "D:bar")
    return 3;
  if ((p / "/bar").native() != L"C:/bar")
    return 4;
  if ((P("C:") / "").native() != L"C:")
    return 5;
  p = P("//server/share") / "file";
  if (!p.is_absolute() || p.root_name() != "//server" ||
      p.generic_string() != "//server/share/file")
    return 6;
  if (p.make_preferred().native() != L"\\\\server\\share\\file")
    return 7;
  if ((P("//host") / "a").generic_string() != "//host/a")
    return 8;
  if (P(L"a\\b/").lexically_normal().native() != L"a\\b\\")
    return 9;
  if (!P("a/C:x/y").lexically_relative("a").empty())
    return 10;
#else
  static_assert(std::is_same_v<P::value_type, char>);
  static_assert(P::preferred_separator == '/');
  if (P("C:foo").has_root_name())
    return 1;
  if ((P("C:foo") / "C:bar").native() != "C:foo/C:bar")
    return 2;
  if (P("//server/share").root_name() != "")
    return 3;
  if (P("a\\b").filename() != "a\\b")
    return 4;
#endif
  return 42;
}
