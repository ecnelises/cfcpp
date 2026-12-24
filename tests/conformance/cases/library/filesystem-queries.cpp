/* cf-test
purpose = "Query space and current and temporary directories and distinguish absent targets from unknown status."
clauses = ["fs.op.status", "fs.op.space", "fs.op.current.path", "fs.op.temp.dir.path", "fs.op.weakly.canonical", "fs.op.exists", "fs.err.report"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
namespace fs = std::filesystem;
int main() {
  std::error_code ec;
  if (fs::status("not-here", ec).type() != fs::file_type::not_found || !ec)
    return 1;
  if (fs::exists("not-here", ec) || ec)
    return 2;
  if (!fs::exists(fs::temp_directory_path()) || !fs::is_directory("."))
    return 3;
  if (!fs::current_path().is_absolute() ||
      !fs::equivalent(".", fs::current_path()))
    return 4;
  if (fs::absolute("x") != fs::current_path() / "x")
    return 5;
  if (fs::weakly_canonical("./x/./y/../a") != fs::current_path() / "x/a")
    return 6;
  if (fs::file_size("no", ec) != std::uintmax_t(-1) || !ec)
    return 7;
  try {
    (void)fs::canonical("no");
    return 8;
  } catch (const fs::filesystem_error &e) {
    if (e.path1() != "no" || e.code() != std::errc::no_such_file_or_directory)
      return 9;
  }
  if (!fs::space(".", ec).capacity || ec)
    return 10;
  return 42;
}
