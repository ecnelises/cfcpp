/* cf-test
purpose = "A stream buffer exception sets badbit and can propagate the original exception."
clauses = ["time.parse"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

struct Bad : std::streambuf {
  int_type underflow() override { throw 42; }
};
int main() {
  Bad b;
  std::istream in(&b);
  day d(17);
  in >> parse("%d", d);
  if (!in.bad() || d != day(17))
    return 1;
  in.clear();
  in.exceptions(std::ios_base::badbit);
  try {
    in >> parse("%d", d);
  } catch (int n) {
    return in.bad() && d == day(17) ? n : 2;
  }
  return 3;
}
