/* cf-test
purpose = "Resize, link and rename files and remove the resulting tree without following a dangling directory link."
clauses = ["fs.op.create.directories", "fs.op.resize.file", "fs.op.create.hard.lk", "fs.op.create.dir.symlk", "fs.op.permissions", "fs.op.rename", "fs.op.remove.all"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <fstream>
namespace fs = std::filesystem;
int main() {
  if (!fs::create_directories("cf-demo/a/b/"))
    return 1;
  if (fs::create_directories("cf-demo/a/b") || fs::is_empty("cf-demo/a"))
    return 2;
  fs::path p = "cf-demo/a/b/x";
  {
    std::ofstream f(p);
    f << "abc";
  }
  if (fs::file_size(p) != 3 || fs::is_empty(p))
    return 3;
  fs::resize_file(p, 8192);
  if (fs::file_size(p) != 8192)
    return 4;
  fs::create_hard_link(p, "cf-demo/l");
  if (fs::hard_link_count(p) != 2 || !fs::equivalent(p, "cf-demo/l"))
    return 5;
  fs::create_directory_symlink("a/b", "cf-demo/dir");
  if (!fs::is_directory("cf-demo/dir") || !fs::is_symlink("cf-demo/dir") ||
      fs::read_symlink("cf-demo/dir") != "a/b")
    return 6;
  fs::rename("cf-demo/a", "cf-demo/d");
  if (fs::exists("cf-demo/dir") || !fs::is_symlink("cf-demo/dir"))
    return 7;
  auto time = fs::file_time_type(std::chrono::nanoseconds(-123456700));
  fs::last_write_time("cf-demo/l", time);
  if (fs::last_write_time("cf-demo/d/b/x") != time)
    return 8;
  fs::permissions("cf-demo/l", fs::perms::owner_read);
  auto bits = fs::status("cf-demo/l").permissions();
  if ((bits & fs::perms::owner_read) == fs::perms::none ||
      (bits & fs::perms::owner_write) != fs::perms::none)
    return 9;
  fs::permissions("cf-demo/l", fs::perms::owner_write, fs::perm_options::add);
  std::error_code ec;
  if (fs::remove("cf-demo/d", ec) || !ec)
    return 10;
  if (fs::remove_all("cf-demo", ec) != 6 || ec)
    return 11;
  if (fs::remove("cf-demo", ec) || ec)
    return 12;
  return 42;
}
