/* cf-test
purpose = "Specify a view, allocator and open mode together."
clauses = ["stringbuf.cons","istringstream.cons"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
#include <iomanip>
#include <string_view>
int main() {
  std::string_view v = "hello";
  std::allocator<char> a;
  std::stringbuf b(v, a);
  std::istringstream s(v, std::ios::in, a);
  return s.str() == b.str() && b.get_allocator() == a ? 42 : 1;
}
