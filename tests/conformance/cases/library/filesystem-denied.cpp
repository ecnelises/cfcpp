/* cf-test
purpose = "Skip inaccessible directories on request and close the traversal after an error."
clauses = ["fs.dir.itr.members", "fs.rec.dir.itr.members", "fs.enum.dir.opts", "fs.op.permissions"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <fstream>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  using D = fs::directory_iterator;
  using R = fs::recursive_directory_iterator;
  auto skip = fs::directory_options::skip_permission_denied;
  fs::create_directories("d/a/b");
  std::error_code ec;
#ifndef _WIN32
  fs::permissions("d/a", fs::perms::none);
  D first("d/a", ec);
  if (ec) {
    if (ec != std::errc::permission_denied || first != D{})
      return 1;
    if (D("d/a", skip, ec) != D{} || ec)
      return 2;
    R it("d", skip);
    if (it == R{} || it.increment(ec) != R{} || ec)
      return 3;
    it = R("d");
    if (it.increment(ec) != R{} || !ec)
      return 4;
  }
  fs::permissions("d/a", fs::perms::owner_all);
#endif
  if (D("not-here", skip, ec) != D{} || !ec)
    return 5;
  if (R("not-here", skip, ec) != R{} || !ec)
    return 6;
  return fs::remove_all("d") == 3 ? 42 : 7;
}
