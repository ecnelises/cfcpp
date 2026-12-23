/* cf-test
purpose = "Append to an output stream initialized from string_view."
clauses = ["ostringstream.cons"]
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
  std::string_view v = "abc";
  std::ostringstream s(v, std::ios::ate);
  s << 42;
  return s.view() == "abc42" ? 42 : 1;
}
