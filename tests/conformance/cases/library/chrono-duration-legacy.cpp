/* cf-test
purpose = "Use comparison operators on a representation with no three-way comparison."
clauses = ["time.duration.comparisons", "time.point.comparisons"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
struct Count {
  int n;
  constexpr Count(int x = 0) : n(x) {}
  constexpr bool operator==(Count b) const { return n == b.n; }
  constexpr bool operator<(Count b) const { return n < b.n; }
};
using D = std::chrono::duration<Count>;
struct Epoch {};
using P = std::chrono::time_point<Epoch, D>;
constexpr D a(Count(3)), b(Count(5));
static_assert(a < b && b > a && a <= b && b >= a && a != b);
static_assert(P(a) < P(b) && P(b) > P(a) && P(b) >= P(a));
int main() { return P(a) != P(b) ? 42 : 0; }
