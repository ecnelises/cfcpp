/* cf-test
purpose = "Round large signed counts using a numerator product wider than the destination."
clauses = ["time.duration.cast"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std;
using namespace chrono;
using Source = duration<long long, ratio<2, 3>>;
constexpr long long high = 9223372036854775807LL;
static_assert(floor<seconds>(Source(high)).count() == 6148914691236517204LL);
static_assert(ceil<seconds>(Source(high)).count() == 6148914691236517205LL);
static_assert(round<seconds>(Source(high)).count() == 6148914691236517205LL);
static_assert(floor<seconds>(Source(-high - 1)).count() ==
              -6148914691236517206LL);
static_assert(ceil<seconds>(Source(-high - 1)).count() ==
              -6148914691236517205LL);
static_assert(round<seconds>(seconds::max()) == seconds::max());
int main() { return 42; }
