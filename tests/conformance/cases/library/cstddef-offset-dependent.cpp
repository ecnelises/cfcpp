/* cf-test
purpose = "A dependent type argument delays member lookup until the class is known."
clauses = ["support.types.layout"]
mode = "run"
result = 42
hosted = false
*/
#include <cstddef>
template <class T> constexpr auto start() { return offsetof(T, value); }
struct A {
  int n;
  short value;
};
int main() {
  static_assert(start<A>() == sizeof(int));
  return start<A>() + 38;
}
