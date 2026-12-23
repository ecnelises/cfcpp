/* cf-test
purpose = "Round a fractional tick toward the requested bound and select the even tick at a tie."
clauses = ["time.duration.alg", "time.duration.cast", "time.duration.comparisons"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std;
using namespace chrono;
static_assert(abs(seconds(-3)) == seconds(3));
static_assert((milliseconds(3) <=> seconds(2)) < 0);
static_assert(round<seconds>(duration<double>(-2.5)) == seconds(-2));
static_assert(ceil<seconds>(duration<double>(-2.3)) == seconds(-2));
static_assert(floor<seconds>(duration<double>(-2.3)) == seconds(-3));
static_assert(floor<duration<float>>(duration<double>(1.99999999)).count() < 2);
int main() { return (seconds(6) * 7).count(); }
