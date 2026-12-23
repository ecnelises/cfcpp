/* cf-test
purpose = "Decimal separators use the formatting locale only in localized chrono fields."
clauses = ["time.format", "time.duration.io"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

struct Comma : std::numpunct<char> {
  char do_decimal_point() const override { return ','; }
};
int main() {
  std::locale loc(std::locale::classic(), new Comma());
  auto s = std::format(loc, "{:%S} {:L%S} {:.{}L%Q}", 1234ms, 1234ms,
                       duration<double>(2.5), 3);
  return s == "01.234 01,234 2,500" ? 42 : 1;
}
