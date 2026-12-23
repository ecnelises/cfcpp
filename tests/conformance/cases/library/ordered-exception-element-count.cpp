/* cf-test
purpose = "Balance mapped construction and destruction when comparison throws."
clauses = ["associative.reqmts.except"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
struct X {
  int n;
  static inline int live;
  X(int i) : n(i) { ++live; }
  ~X() { --live; }
};
struct F {
  bool operator()(int x, int y) const {
    if (x == 0 || y == 0)
      throw 1;
    return x < y;
  }
};
int main() {
  {
    std::map<int, X, F> m;
    m.emplace(1, 42);
    try {
      m.emplace(0, 1);
      return 1;
    } catch (int) {
    }
    if (X::live != 1 || m.size() != 1)
      return 2;
  }
  return X::live ? 3 : 42;
}
