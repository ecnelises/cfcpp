/* cf-test
purpose = "Check status, link counts and invalidation across replacement of an existing file."
clauses = ["fs.op.create.hard.lk", "fs.op.create.symlink", "fs.op.symlink.status", "fs.op.hard.lk.ct", "fs.op.equivalent", "fs.op.rename"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <fstream>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  {
    std::ofstream a("a"), b("b");
    a << "ab";
    b << "xyz";
  }
  fs::create_hard_link("b", "other");
  fs::create_symlink("b", "s");
  if (fs::hard_link_count("other") != 2 || fs::file_size("s") != 3)
    return 1;
  fs::rename("a", "b");
  if (fs::hard_link_count("other") != 1 || fs::equivalent("other", "b") ||
      fs::file_size("s") != 2)
    return 2;
  fs::remove("b");
  std::error_code ec;
  if (fs::exists("s", ec) || ec || !fs::is_symlink(fs::symlink_status("s")))
    return 3;
  if (fs::status("s", ec).type() != fs::file_type::not_found || !ec)
    return 4;
  if (!fs::remove("s", ec) || ec || fs::remove("s", ec) || ec ||
      !fs::remove("other"))
    return 5;
  return 42;
}
