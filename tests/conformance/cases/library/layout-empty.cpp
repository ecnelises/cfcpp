/* cf-test
purpose = "Empty bases share the address of a standard-layout first member without overwriting it on assignment."
clauses = ["class.prop","class.mem","support.types.layout"]
mode = "run"
result = 42
hosted = false
*/
#include <type_traits>
#include <cstddef>
struct E {};
struct F {};
struct S : E, F {
  int n;
};
static_assert(offsetof(S, n) == 0);
int main() {
  S value{{}, {}, 42};
  E &e = value;
  F &f = value;
  e = E{};
  f = F{};
  return static_cast<void *>(&e) == static_cast<void *>(&f) ? value.n : 0;
}
