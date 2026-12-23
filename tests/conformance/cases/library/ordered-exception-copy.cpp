/* cf-test
purpose = "Dispose of any partially copied values during unwinding."
clauses = ["set.cons","container.requirements.general"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
struct X {
  int n;
  static inline int live;
  X(int i) : n(i) { ++live; }
  X(const X &x) : n(x.n) {
    if (n == 22)
      throw n;
    ++live;
  }
  ~X() { --live; }
  bool operator<(const X &b) const { return n < b.n; }
};
int main() {
  {
    std::set<X> s;
    s.emplace(20);
    s.emplace(22);
    try {
      std::set<X> t = s;
      return 1;
    } catch (int) {
    }
    if (X::live != 2 || s.size() != 2)
      return 2;
  }
  return X::live == 0 ? 42 : 3;
}
