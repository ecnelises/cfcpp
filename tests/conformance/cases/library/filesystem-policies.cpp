/* cf-test
purpose = "Copy symlinks including dangling targets and distinguish hard links from independent copies."
clauses = ["fs.op.copy", "fs.op.copy.symlink", "fs.enum.copy.opts"]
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
  using O = fs::copy_options;
  fs::create_directory("src");
  {
    std::ofstream f("src/data");
    f << "123";
  }
  std::error_code ec;
  fs::copy("src/data", "src/s", O::create_symlinks, ec);
  if (!created("src/s", ec) || fs::is_symlink("src/s") != symbolic ||
      (symbolic && !fs::equivalent("src/s", "src/data")))
    return 1;
  fs::create_symlink("missing", "src/dangling", ec);
  if (!created("src/dangling", ec))
    return 2;
  if (symbolic) {
    fs::copy_symlink("src/dangling", "src/d2");
    if (!fs::is_symlink("src/d2") || fs::read_symlink("src/d2") != "missing")
      return 8;
  }
  fs::copy("src", "tree", O::skip_symlinks | O::recursive);
  if (fs::is_symlink("tree/dangling") || fs::exists("tree/s") ||
      fs::file_size("tree/data") != 3 ||
      fs::equivalent("tree/data", "src/data"))
    return 3;
  fs::copy("src", "other", O::create_symlinks, ec);
  if (ec != std::errc::is_a_directory)
    return 4;
  fs::copy("src/data", "linked", O::create_hard_links, ec);
  if (!created("linked", ec, true) || (hard && !fs::equivalent("linked", "src/data")))
    return 5;
  fs::create_directory("dest");
  fs::copy("src/data", "dest");
  if (fs::file_size("dest/data") != 3)
    return 6;
  if (fs::remove("linked") != hard || fs::remove_all("src") != 2u + 3u * symbolic ||
      fs::remove_all("dest") != 2 || fs::remove_all("tree") != 2)
    return 7;
  return 42;
}
