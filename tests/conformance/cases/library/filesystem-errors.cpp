/* cf-test
purpose = "Clear a reused error code on successful paths and preserve source and destination in exceptions."
clauses = ["fs.err.report", "fs.op.equivalent", "fs.op.file.size", "fs.op.remove", "fs.op.resize.file", "fs.op.create.directory", "fs.op.copy.file"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <fstream>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  std::error_code ec;
  if (fs::equivalent("bad", ".", ec) || !ec ||
      fs::hard_link_count("bad", ec) != std::uintmax_t(-1) || !ec)
    return 1;
  if (fs::file_size(".", ec) != std::uintmax_t(-1) || !ec)
    return 2;
  if (fs::last_write_time("bad", ec) != fs::file_time_type::min() || !ec)
    return 3;
  auto all = std::uintmax_t(-1);
  if (fs::space("bad", ec) != fs::space_info{all, all, all} || !ec)
    return 4;
  if (fs::remove_all("bad", ec) || ec)
    return 5;
  if (fs::create_directory(".", ec) || ec)
    return 6;
  fs::resize_file("bad", 10, ec);
  if (!ec)
    return 7;
  try {
    fs::copy_file("bad", "dest");
    return 8;
  } catch (const fs::filesystem_error &err) {
    if (err.path1() != "bad" || err.path2() != "dest" ||
        err.code() != std::errc::no_such_file_or_directory)
      return 9;
  }
  try {
    fs::directory_iterator it("bad");
    return 10;
  } catch (const fs::filesystem_error &err) {
    if (err.path1() != "bad" || !err.path2().empty())
      return 11;
  }
  try {
    fs::rename("bad", "dest");
    return 12;
  } catch (const fs::filesystem_error &err) {
    if (err.path1() != "bad" || err.path2() != "dest")
      return 13;
  }
  return 42;
}
