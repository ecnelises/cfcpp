/* cf-test
purpose = "Apply unary plus by converting the duration without applying unary plus to the representation."
clauses = ["time.duration.arithmetic", "time.traits.specializations"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
struct Number {
  int n;
  constexpr Number(int v) : n(v) {}
  constexpr Number operator+() const { return 0; }
  constexpr Number operator-() const { return -n; }
};
using Duration = std::chrono::duration<Number>;
constexpr Duration d(Number(42));
static_assert((-d).count().n == -42);
int main() { return (+d).count().n; }
