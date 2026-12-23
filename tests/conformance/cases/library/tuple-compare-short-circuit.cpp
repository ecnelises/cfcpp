/* cf-test
purpose = "A decisive first element avoids all subsequent accesses"
clauses = ["tuple.rel"]
mode = "run"
result = 42
hosted = true
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
struct X {
  static inline int count = 0;
  friend bool operator==(X, X) {
    ++count;
    return true;
  }
  friend bool operator<(X, X) {
    ++count;
    return false;
  }
};
int main() {
  auto t = std::make_tuple(40, X{}), u = std::make_tuple(42, X{});
  return t != u && t < u && X::count == 0 ? 42 : 0;
}
