/* cf-test
purpose = "Release all elements built before an iterator constructor throws."
clauses = ["multiset.cons","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
struct X {
  int n;
  static inline int live;
  X(int i) : n(i) {
    if (n == 0)
      throw n;
    ++live;
  }
  ~X() { --live; }
  bool operator<(const X &b) const { return n < b.n; }
};
int main() {
  int a[] = {20, 22, 0, 42};
  try {
    std::multiset<X> s(a, a + 4);
    return 1;
  } catch (int) {
  }
  return X::live == 0 ? 42 : 3;
}
