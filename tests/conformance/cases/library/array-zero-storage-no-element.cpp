/* cf-test
purpose = "Keep the element constructor and loop body unexecuted."
clauses = ["array.zero"]
mode = "run"
result = 42
*/
#include <array>
struct X {
  static inline int n;
  X() { ++n; }
};
int main() {
  std::array<X, 0> a{{}};
  for (const auto &v : a) {
    (void)v;
    return 0;
  }
  return X::n == 0 ? 42 : 1;
}
