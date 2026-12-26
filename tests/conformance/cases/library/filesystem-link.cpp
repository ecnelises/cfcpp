/* cf-test
purpose = "Check status, link counts and invalidation across replacement of an existing file."
clauses = ["fs.op.create.hard.lk", "fs.op.create.symlink", "fs.op.symlink.status", "fs.op.hard.lk.ct", "fs.op.equivalent", "fs.op.rename"]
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
  {
    std::ofstream a("a"), b("b");
    a << "ab";
    b << "xyz";
  }
  std::error_code ec;
  fs::create_hard_link("b", "other", ec);
  if (!created("other", ec, true))
    return 6;
  fs::create_symlink("b", "s", ec);
  if (!created("s", ec))
    return 7;
  if (fs::hard_link_count("b") != 1u + hard || fs::file_size(symbolic ? "s" : "b") != 3)
    return 1;
  fs::rename("a", "b");
  if ((hard && (fs::hard_link_count("other") != 1 || fs::equivalent("other", "b"))) ||
      fs::file_size(symbolic ? "s" : "b") != 2)
    return 2;
  fs::remove("b");
  if (fs::exists("s", ec) || ec || fs::is_symlink(fs::symlink_status("s")) != symbolic)
    return 3;
  if (fs::status("s", ec).type() != fs::file_type::not_found || !ec)
    return 4;
  if (fs::remove("s", ec) != symbolic || ec || fs::remove("s", ec) || ec ||
      fs::remove("other") != hard)
    return 5;
  return 42;
}
