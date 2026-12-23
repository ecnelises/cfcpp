/* cf-test
purpose = "Constrain unrepresentable period conversions and reduce the common period."
clauses = ["time.duration.cons", "time.traits.specializations"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std;
using namespace chrono;
using A = duration<long long, ratio<1, 9223372036854775807LL>>;
using B = duration<long long, ratio<9223372036854775807LL>>;
static_assert(!is_constructible_v<A, B> && !is_constructible_v<B, A>);
using C = duration<int, ratio<14, 15>>;
using D = duration<long, ratio<21, 10>>;
static_assert(is_same_v<common_type_t<C, D>, duration<long, ratio<7, 30>>>);
static_assert(is_same_v<duration<int, ratio<7, 14>>::period, ratio<1, 2>>);
int main() { return (C(6) + D(2)).count(); }
