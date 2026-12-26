/* cf-test
purpose = "Copy large binary files in blocks, skip older sources and preserve links across a tree."
clauses = ["fs.op.copy", "fs.op.copy.file", "fs.op.copy.symlink", "fs.enum.copy.opts", "fs.op.last.write.time"]
mode = "run"
result = 42
hosted = true
filesystem_links = true
*/
#include "filesystem_links.hpp"
#include <fstream>
namespace fs = std::filesystem;
using O = fs::copy_options;
int main() {
  fs::create_directories("copy/src/a");
  fs::path p = "copy/src/a/data";
  fs::path q = "copy/src/data";
  {
    std::ofstream f(p, std::ios::binary);
    f << "example";
  }
  fs::resize_file(p, 17055);
  if (!fs::copy_file(p, q) || fs::file_size(q) != 17055)
    return 1;
  std::error_code ec;
  if (fs::copy_file(p, q, ec) || !ec)
    return 2;
  if (fs::copy_file(p, q, O::skip_existing, ec) || ec)
    return 3;
  fs::resize_file(q, 3);
  auto time = fs::file_time_type(std::chrono::seconds(1500000000));
  fs::last_write_time(p, time);
  if (fs::copy_file(p, q, O::update_existing, ec) || ec ||
      fs::file_size(q) != 3)
    return 4;
  fs::last_write_time(q, time - std::chrono::seconds(2));
  if (!fs::copy_file(p, q, O::update_existing, ec) || ec ||
      fs::file_size(q) != 17055)
    return 5;
  fs::copy(p, "copy/link", O::create_hard_links, ec);
  if (!created("copy/link", ec, true))
    return 11;
  if (hard && (fs::copy_file(p, "copy/link", O::overwrite_existing, ec) ||
               !ec || fs::file_size(p) != 17055))
    return 6;
  fs::copy("copy/src", "copy/shallow");
  if (!fs::exists("copy/shallow/data") || fs::exists("copy/shallow/a"))
    return 7;
  fs::copy("copy/src", "copy/dirs", O::recursive | O::directories_only);
  if (!fs::is_directory("copy/dirs/a") || fs::exists("copy/dirs/data"))
    return 8;
  fs::create_symlink("data", "copy/src/s", ec);
  if (!created("copy/src/s", ec))
    return 12;
  fs::copy("copy/src", "copy/deep", O::recursive | O::copy_symlinks);
  if (fs::file_size("copy/deep/a/data") != 17055 ||
      (symbolic && fs::read_symlink("copy/deep/s") != "data"))
    return 9;
  if (fs::remove_all("copy") != 13u + hard + 2u * symbolic)
    return 10;
  return 42;
}
