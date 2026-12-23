/* cf-test
purpose = "Accept exact endpoints and call the literal function with a runtime argument."
clauses = ["time.duration.literals", "lex.ext", "over.literal"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
static_assert(0x7fff'ffff'ffff'ffffms == milliseconds::max());
static_assert(9223372036854775807s == seconds::max());
static_assert(0b101010min == minutes(42));
static_assert((073us).count() == 59);
static_assert((1e20ns).count() > 0);
seconds value(unsigned long long n) {
  return std::chrono_literals::operator""s(n);
}
int main() { return value(42).count(); }
