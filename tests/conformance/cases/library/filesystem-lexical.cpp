/* cf-test
purpose = "Resolve dot segments and compute relative paths without accessing any directory."
clauses = ["fs.path.generic", "fs.path.gen"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
namespace fs = std::filesystem;
int main() {
  using P = fs::path;
  if (P("a/./b/..").lexically_normal() != "a/")
    return 1;
  if (P("/a//b/..//../..").lexically_normal() != "/")
    return 2;
  if (P("a/../../../").lexically_normal() != "../..")
    return 3;
  if (P("a/./b").lexically_relative("a/c/d") != "../.././b")
    return 4;
  if (P("a/b").lexically_relative("a/c/../../d/..") != "")
    return 5;
  if (P("a/b").lexically_proximate("a/c/../../d/..") != "a/b")
    return 6;
  if (P("a/b").lexically_relative("a/b/") != ".")
    return 7;
  if (P("a/b").lexically_relative("a/b") != ".")
    return 8;
  if (!P().lexically_normal().empty())
    return 9;
  return 42;
}
