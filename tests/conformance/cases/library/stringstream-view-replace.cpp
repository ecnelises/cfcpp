/* cf-test
purpose = "Replace a stream sequence with a selected view."
clauses = ["stringstream.members"]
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
  std::string_view v = "string";
  std::stringstream s;
  s.str(v.substr(1, 3));
  s << 'X';
  return s.view() == "Xri" ? 42 : 1;
}
