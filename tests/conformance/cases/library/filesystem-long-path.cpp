/* cf-test
purpose = "Open, copy and rename a file through long absolute and relative paths."
clauses = ["fs.op.create.directories", "fs.op.absolute", "fs.op.copy.file", "fs.op.rename", "fs.op.remove.all"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;
int main() {
  fs::path root = "tree";
  auto dir = root / std::string(100, 'a') / std::string(100, 'b') /
             std::string(100, 'c');
  if (!fs::create_directories(dir))
    return 1;
  auto src = dir / "." / "entry";
  auto dst = fs::absolute(dir) / "copy";
  {
    std::ofstream out(src, std::ios::binary);
    out << "ABC";
    if (!out)
      return 2;
  }
  if (!fs::copy_file(src, dst) || fs::file_size(dst) != 3)
    return 3;
  fs::rename(dst, dir / "renamed");
  {
    std::ifstream in(dir / "renamed", std::ios::binary);
    if (in.get() != 'A' || in.get() != 'B' || in.get() != 'C' || in.get() != -1)
      return 4;
  }
  return fs::remove_all(root) == 6 ? 42 : 5;
}
