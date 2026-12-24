/* cf-test
purpose = "Resolve links before parent components and normalize a missing suffix."
clauses = ["fs.op.canonical", "fs.op.weakly.canonical", "fs.op.relative", "fs.op.proximate", "fs.op.read.symlink"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <fstream>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  fs::create_directories("tree/a/b");
  fs::create_directory_symlink("a/b", "tree/alias");
  auto parent = fs::canonical("tree/alias/..");
  if (parent != fs::canonical("tree/a"))
    return 1;
  auto future = fs::weakly_canonical("tree/alias/../new/../next");
  if (future != parent / "next")
    return 2;
  if (fs::relative("tree/alias", "tree/a") != "b" ||
      fs::proximate("tree/a", "tree/alias") != "..")
    return 3;
  if (!fs::equivalent("tree/alias", "tree/a/b") ||
      !fs::is_symlink("tree/alias"))
    return 4;
  if (fs::remove_all("tree/alias") != 1 || !fs::is_directory("tree/a/b"))
    return 5;
  return fs::remove_all("tree") == 3 ? 42 : 6;
}
