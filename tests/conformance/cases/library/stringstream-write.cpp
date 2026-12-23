/* cf-test
purpose = "Build a string from successive formatted insertions."
clauses = ["ostringstream.members"]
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
  std::ostringstream s;
  s << "answer = " << 42;
  return s.str() == "answer = 42" ? 42 : 1;
}
