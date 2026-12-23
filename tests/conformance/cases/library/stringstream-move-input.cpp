/* cf-test
purpose = "Move the input cursor and clear the old unformatted count."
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
  std::istringstream x("xy");
  x.get();
  std::istringstream y(std::move(x));
  return y.gcount() == 1 && x.gcount() == 0 && y.get() == 'y' ? 42 : 0;
}
