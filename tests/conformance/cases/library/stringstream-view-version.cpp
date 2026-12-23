/* cf-test
purpose = "Advertise direct construction and replacement from views."
clauses = ["sstream.syn"]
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
#include <version>
static_assert(__cpp_lib_sstream_from_string_view >= 202306L);
int main() {
  std::stringbuf b("ab");
  b.str("42");
  return b.view() == "42" ? 42 : 1;
}
