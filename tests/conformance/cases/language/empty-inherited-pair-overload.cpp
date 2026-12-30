/* cf-test
purpose = "Prefer the rvalue-reference pair overload for a nested empty list initializing a class with inherited constructors."
clauses = ["over.ics.list", "pairs.pair"]
mode = "run"
result = 42
*/
#include <utility>
struct D {
  D() = default;
  template<class T> D(T, T) {}
};
struct V : D {
  using D::D;
};
struct K {
  int n = 42;
};
using P = std::pair<K, V>;
int f(const P &) { return 1; }
int f(P &&) { return 42; }
int main() {
  K k;
  return f({k, {}});
}
