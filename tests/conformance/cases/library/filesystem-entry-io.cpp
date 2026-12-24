/* cf-test
purpose = "Quote a directory entry and recognize exhausted iterators with the default sentinel."
clauses = ["fs.dir.entry.io", "fs.dir.itr.members", "fs.rec.dir.itr.members"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <filesystem>
#include <ranges>
#include <sstream>
namespace fs = std::filesystem;
static_assert(
    std::sentinel_for<std::default_sentinel_t, fs::directory_iterator>);
static_assert(std::sentinel_for<std::default_sentinel_t,
                                fs::recursive_directory_iterator>);
int main() {
  fs::create_directory("with spaces");
  fs::directory_entry d("with spaces");
  std::ostringstream os;
  os << d;
  if (os.str() != "\"with spaces\"")
    return 1;
  if (std::default_sentinel != fs::directory_iterator(d) ||
      fs::recursive_directory_iterator(d) != std::default_sentinel)
    return 2;
  fs::remove(d);
  return 42;
}
