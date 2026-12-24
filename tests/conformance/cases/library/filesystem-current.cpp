/* cf-test
purpose = "Retain resolved working directories and recover from a failed change of directory."
clauses = ["fs.op.current.path", "fs.op.absolute", "fs.op.canonical", "fs.op.proximate", "fs.op.relative"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <fstream>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  auto before = fs::current_path();
  fs::create_directories("tree/leaf");
  fs::current_path("tree/leaf");
  auto now = fs::current_path();
  if (!now.is_absolute() || !fs::equivalent(now, before / "tree" / "leaf") ||
      fs::absolute("name") != now / "name")
    return 1;
  if (fs::canonical("..") != now.parent_path() || fs::relative("..") != ".." ||
      fs::proximate(before) != P("../.."))
    return 2;
  std::error_code ec;
  fs::current_path("no", ec);
  if (!ec || fs::current_path(ec) != now || ec)
    return 3;
  fs::current_path(before);
  return fs::remove_all("tree") == 2 ? 42 : 4;
}
