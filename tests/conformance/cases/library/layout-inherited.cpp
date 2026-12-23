/* cf-test
purpose = "The nonempty base of a standard-layout class starts at offset zero."
clauses = ["class.prop","class.mem","support.types.layout"]
mode = "run"
result = 42
hosted = false
*/
#include <type_traits>
#include <cstddef>
struct E {};
struct A {
  int n;
};
struct D : E, A {};
static_assert(offsetof(D, n) == 0);
int main() {
  D d{{}, {42}};
  return &d.n == static_cast<int *>(static_cast<void *>(&d)) ? d.n : 0;
}
