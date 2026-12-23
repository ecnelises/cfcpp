/* cf-test
purpose = "Move both the formatting flags and output cursor."
clauses = ["ostringstream.cons"]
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
  std::ostringstream x;
  x << std::hex << 32;
  std::ostringstream y(std::move(x));
  y << 42;
  return y.view() == "202a" ? 42 : 1;
}
