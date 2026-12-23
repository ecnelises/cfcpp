/* cf-test
purpose = "Apply stream width to the complete count and unit for ordinary and custom periods."
clauses = ["time.duration.io"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <iomanip>
#include <sstream>
using namespace std::chrono;
int main() {
  std::ostringstream os;
  os << std::setw(7) << milliseconds(500) << ' ' << microseconds(2) << ' '
     << duration<int, std::ratio<13, 7>>{21} << ' ' << days(3);
  if (os.str() != "  500ms 2us 21[13/7]s 3d")
    return 1;
  std::wostringstream w;
  w << minutes(3) << hours(2) << duration<double, std::ratio<2>>{3.5};
  return w.str() == L"3min2h3.5[2]s" ? 42 : 2;
}
