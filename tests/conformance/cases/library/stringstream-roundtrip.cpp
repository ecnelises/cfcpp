/* cf-test
purpose = "Extract from an initially empty stream after writing to it."
clauses = ["stringstream.cons"]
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
  s << 6 << ' ' << 7;
  int a = 0, b = 0;
  s >> a >> b;
  return s.eof() && !s.fail() ? a * b : 1;
}
