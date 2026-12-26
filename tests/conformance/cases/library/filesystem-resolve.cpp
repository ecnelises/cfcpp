/* cf-test
purpose = "Resolve links before parent components and normalize a missing suffix."
clauses = ["fs.op.canonical", "fs.op.weakly.canonical", "fs.op.relative", "fs.op.proximate", "fs.op.read.symlink"]
mode = "run"
result = 42
hosted = true
filesystem_links = true
*/
#include "filesystem_links.hpp"
#include <fstream>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  fs::create_directories("tree/a/b");
  std::error_code ec;
  fs::create_directory_symlink("a/b", "tree/alias", ec);
  if (!created("tree/alias", ec))
    return 7;
  P dir = symbolic ? "tree/alias" : "tree/a/b";
  auto parent = fs::canonical(dir / "..");
  if (parent != fs::canonical("tree/a"))
    return 1;
  auto future = fs::weakly_canonical(dir / "../new/../next");
  if (future != parent / "next")
    return 2;
  if (fs::relative(dir, "tree/a") != "b" ||
      fs::proximate("tree/a", dir) != "..")
    return 3;
  if (!fs::equivalent(dir, "tree/a/b") || fs::is_symlink(dir) != symbolic)
    return 4;
  if (fs::remove_all("tree/alias") != unsigned(symbolic) || !fs::is_directory("tree/a/b"))
    return 5;
  return fs::remove_all("tree") == 3 ? 42 : 6;
}
