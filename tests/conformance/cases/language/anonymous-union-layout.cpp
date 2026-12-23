/* cf-test
purpose = "Use one storage slot and one displacement for all injected members."
clauses = ["class.union.anon","support.types.layout"]
mode = "run"
result = 42
hosted = true
*/
#include <cstddef>
struct X {
  int pre;
  union {
    int a;
    int b;
  };
  int tail;
};
static_assert(offsetof(X, a) == offsetof(X, b));
static_assert(offsetof(X, a) > offsetof(X, pre));
static_assert(offsetof(X, b) < offsetof(X, tail));
int main() {
  X v{1, {2}, 39};
  return v.pre + v.a + v.tail;
}
