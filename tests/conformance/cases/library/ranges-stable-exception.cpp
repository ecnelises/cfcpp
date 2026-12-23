/* cf-test
purpose = "Release temporaries after a comparison throws during sorting."
clauses = ["stable.sort"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct X {
  int n;
  static inline int live = 0;
  X(int i) : n(i) { ++live; }
  X(X &&x) : n(x.n) { ++live; }
  X &operator=(X &&x) {
    n = x.n;
    return *this;
  }
  ~X() { --live; }
};
int main() {
  try {
    X a[] = {40, 2, 3, 4};
    std::ranges::stable_sort(
        a,
        [](int x, int y) {
          if (x == 3 || y == 3)
            throw 1;
          return x < y;
        },
        &X::n);
  } catch (int) {
    return X::live == 0 ? 42 : 1;
  }
  return 2;
}
