/* cf-test
purpose = "Constrain sources to encoded characters and handle iterator pairs and aliased inputs."
clauses = ["fs.path.req", "fs.path.construct", "fs.path.concat", "fs.path.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <list>
#include <type_traits>
namespace fs = std::filesystem;
using P = fs::path;
static_assert(!std::is_constructible_v<P, int>);
static_assert(!std::is_constructible_v<P, const unsigned char *>);
static_assert(std::is_constructible_v<P, const char *>);
static_assert(std::is_constructible_v<P, std::u8string_view>);
static_assert(std::is_nothrow_move_constructible_v<P>);
static_assert(std::is_nothrow_swappable_v<P>);
static_assert(std::is_nothrow_copy_constructible_v<fs::filesystem_error>);
int main() {
  std::list<char16_t> ls{u'a', u'b', u'c'};
  P p(ls.begin(), ls.end());
  p.append("x");
  p += U'!';
  p += u"11";
  p.concat(ls.begin(), ls.end());
  if (p.generic_string() != "abc/x!11abc")
    return 1;
  p = p;
  p = std::move(p);
  if (p.generic_string() != "abc/x!11abc")
    return 2;
  p /= p;
  if (p.generic_u16string() != u"abc/x!11abc/abc/x!11abc")
    return 3;
  p.clear();
  p += std::string_view("x");
  p += p;
  if (p != "xx")
    return 4;
  p.assign(u8"abc").replace_extension(".abc");
  p.replace_filename("def");
  if (p != "def")
    return 5;
  return 42;
}
