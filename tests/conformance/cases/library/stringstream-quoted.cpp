/* cf-test
purpose = "Round-trip embedded spaces, delimiters and escapes."
clauses = ["stringstream.cons","quoted.manip"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
#include <iomanip>
int main() {
  std::stringstream s;
  std::string x = "a b\"\\c";
  s << std::quoted(x);
  std::string y;
  s >> std::quoted(y);
  return x == y ? 42 : 1;
}
