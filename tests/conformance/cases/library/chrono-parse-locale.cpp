/* cf-test
purpose = "Use the imbued decimal separator for fractional seconds."
clauses = ["time.parse", "time.duration.io"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

struct Comma : std::numpunct<char> {
  char do_decimal_point() const override { return ','; }
};
int main() {
  std::istringstream in("01:02:03,56789");
  in.imbue(std::locale(in.getloc(), new Comma));
  milliseconds t;
  in >> parse("%T", t);
  return in && t == milliseconds(3723567) && in.peek() == '8' ? 42 : 1;
}
