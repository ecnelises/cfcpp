/* cf-test
purpose = "A decisive first comparison skips both comparisons of the second element"
clauses = ["pairs.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <utility>
#include <compare>
#include <concepts>
struct X {
  int n;
  static inline int count = 0;
  friend bool operator<(X a, X b) {
    ++count;
    return a.n < b.n;
  }
};
int main() {
  std::pair<int, X> a(42, X{1}), b(43, X{0});
  return a < b && X::count == 0 ? a.first : 0;
}
