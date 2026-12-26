/* cf-test
purpose = "Follow directory links on request, skip a subtree and resume after popping the last level."
clauses = ["fs.class.rec.dir.itr", "fs.rec.dir.itr.members", "fs.enum.dir.opts"]
mode = "run"
result = 42
hosted = true
filesystem_links = true
*/
#include "filesystem_links.hpp"
#include <fstream>
#include <ranges>
namespace fs = std::filesystem;
using Iter = fs::recursive_directory_iterator;
static_assert(std::input_iterator<Iter>);
static_assert(std::ranges::view<Iter>);
static_assert(std::ranges::borrowed_range<Iter>);
static_assert(!std::forward_iterator<Iter>);
int main() {
  fs::create_directories("cf-root/a/b");
  {
    std::ofstream f("cf-root/a/b/x");
    f << "hello";
  }
  std::error_code ec;
  fs::create_directory_symlink("a", "cf-root/link", ec);
  if (!created("cf-root/link", ec))
    return 10;
  fs::create_symlink("missing", "cf-root/bad", ec);
  if (!created("cf-root/bad", ec))
    return 11;
  int count = 0;
  for (auto it = Iter("cf-root"); it != Iter{}; ++it) {
    if (!it.recursion_pending())
      return 1;
    count += it.depth() + 1;
  }
  if (count != (symbolic ? 8 : 6))
    return 2;
  count = 0;
  auto options = fs::directory_options::follow_directory_symlink;
  for (auto it = Iter("cf-root", options, ec); it != Iter{}; it.increment(ec)) {
    if (it.options() != options || ec)
      return 4;
    count += it.depth() + 1;
  }
  if (count != (symbolic ? 13 : 6) || ec)
    return 5;
  Iter it("cf-root/a");
  it.disable_recursion_pending();
  if (it.recursion_pending() || ++it != Iter{})
    return 6;
  it = Iter("cf-root/a");
  ++it;
  if (it.depth() != 1)
    return 7;
  it.pop(ec);
  if (it != Iter{} || ec)
    return 8;
  if (fs::remove_all("cf-root") != 4u + 2u * symbolic)
    return 9;
  return 42;
}
