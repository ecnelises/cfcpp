/* cf-test
purpose = "Walk a directory as a borrowed input view and save a value across postfix increment."
clauses = ["fs.class.directory.iterator", "fs.dir.itr.members", "fs.dir.itr.nonmembers", "fs.dir.entry.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <fstream>
#include <ranges>
namespace fs = std::filesystem;
using Iter = fs::directory_iterator;
static_assert(std::input_iterator<Iter>);
static_assert(std::ranges::view<Iter>);
static_assert(std::ranges::borrowed_range<Iter>);
static_assert(!std::forward_iterator<Iter>);
int main() {
  fs::create_directories("cf-root/a/b");
  {
    std::ofstream f("cf-root/a/x");
    f << "hello";
  }
  int count = 0;
  for (const auto &entry : Iter("cf-root/a")) {
    if (entry.is_directory())
      count += 10;
    else if (entry.is_regular_file() && entry.file_size() == 5)
      ++count;
    else
      return 1;
  }
  if (count != 11)
    return 2;
  Iter i("cf-root/a");
  auto first = *i++;
  if (first == *i || !(first < *i || first > *i))
    return 3;
  if (++i != Iter{})
    return 4;
  std::error_code ec;
  if (Iter("cf-root/bad", ec) != Iter{} || !ec)
    return 5;
  if (Iter("cf-root/a/b", ec) != Iter{} || ec)
    return 6;
  if (fs::remove_all("cf-root") != 4)
    return 7;
  return 42;
}
