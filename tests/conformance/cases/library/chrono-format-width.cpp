/* cf-test
purpose = "Dynamic width and an arbitrary scalar fill are applied to the whole rendered value."
clauses = ["time.format", "time.cal.ymd", "time.duration.io"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <format>
using namespace std::chrono;

int main() {
  auto t = 2024y / 2 / 29;
  if (std::format("{0:·^{1}%Y年%m月}", t, 12) != "·2024年02月·")
    return 1;
  return std::format("{:=>8}", 42ms) == "====42ms" ? 42 : 2;
}
