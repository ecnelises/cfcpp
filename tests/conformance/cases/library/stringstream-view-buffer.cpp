/* cf-test
purpose = "Use an interior string_view as the source buffer."
clauses = ["stringbuf.cons"]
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
  std::string_view v = "abcdef";
  std::stringbuf b(v.substr(1, 3));
  return b.view() == "bcd" ? 42 : 1;
}
