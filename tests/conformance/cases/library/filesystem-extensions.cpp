/* cf-test
purpose = "Distinguish leading dots from extensions and retain empty trailing components."
clauses = ["fs.path.decompose", "fs.path.query", "fs.path.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  P p("dir/.profile");
  if (p.stem() != ".profile" || p.has_extension())
    return 1;
  p.replace_extension("json");
  if (p != "dir/.profile.json")
    return 2;
  p.replace_extension();
  if (p != "dir/.profile")
    return 3;
  p = "a/..";
  if (p.stem() != ".." || !p.extension().empty())
    return 4;
  p = "abc.tar.gz";
  if (p.stem().stem() != "abc" || p.extension() != ".gz")
    return 5;
  p = "x.";
  if (p.stem() != "x" || p.extension() != ".")
    return 6;
  p = "dir/";
  if (p.has_filename() || p.has_stem() || p.parent_path() != "dir")
    return 7;
  p.replace_extension("x");
  return p == "dir/.x" ? 42 : 8;
}
