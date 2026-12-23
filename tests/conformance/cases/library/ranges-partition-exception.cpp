/* cf-test
purpose = "Destroy temporary objects when a partition predicate throws."
clauses = ["alg.partitions"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct X {
  static inline int live = 0;
  int n;
  X(int v) : n(v) { ++live; }
  X(X &&a) : n(a.n) { ++live; }
  X &operator=(X &&a) {
    n = a.n;
    return *this;
  }
  ~X() { --live; }
};
int main() {
  try {
    X x[] = {1, 3, 2, 5, 40};
    std::ranges::stable_partition(x, [](const X &t) {
      if (t.n == 5)
        throw 1;
      return !(t.n % 2);
    });
  } catch (int) {
    return X::live == 0 ? 42 : 1;
  }
  return 2;
}
