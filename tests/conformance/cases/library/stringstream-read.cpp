/* cf-test
purpose = "Read numeric fields from a string passed by value."
clauses = ["istringstream.cons"]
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
  std::istringstream s(" 42 is the answer");
  int n = 0;
  s >> n;
  return s.good() && s.get() == ' ' ? n : 1;
}
