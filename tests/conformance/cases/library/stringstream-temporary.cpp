/* cf-test
purpose = "Read an integer from a temporary input stream."
clauses = ["istream.rvalue","istringstream.cons"]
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
  int n = 0;
  std::istringstream("42") >> n;
  return n;
}
