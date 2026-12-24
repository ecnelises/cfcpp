/* cf-test
purpose = "Refresh attributes and replace filenames while preserving path state after assignment errors."
clauses = ["fs.dir.entry.cons", "fs.dir.entry.mods", "fs.dir.entry.obs"]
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
  fs::directory_entry missing("absent", ec);
  if (!ec || !missing.path().empty())
    return 1;
  fs::create_directory("folder");
  P p = "folder/hello";
  {
    std::ofstream f(p);
    f << "text";
  }
  fs::directory_entry entry(p, ec);
  if (ec || !entry.exists() || !entry.is_regular_file() || entry.is_other() ||
      entry.is_directory() || entry.is_symlink() || entry.is_socket() ||
      entry.is_fifo() || entry.is_character_file() || entry.is_block_file())
    return 2;
  const P &ref = entry;
  if (&ref != &entry.path() || entry.file_size(ec) != 4 || ec ||
      entry.hard_link_count() != 1 ||
      entry.last_write_time() != fs::last_write_time(p))
    return 3;
  fs::resize_file(p, 105);
  entry.refresh();
  if (entry.file_size() != 105)
    return 4;
  entry.replace_filename("bad", ec);
  if (!ec || entry.path() != "folder/bad" || entry.exists(ec) || !ec)
    return 5;
  entry.replace_filename("hello");
  missing.assign(p, ec);
  if (ec || entry != missing || entry.status() != fs::status(p))
    return 6;
  entry.assign("folder");
  if (!entry.is_directory() || entry >= missing)
    return 7;
  if (fs::remove_all("folder") != 2)
    return 8;
  return 42;
}
