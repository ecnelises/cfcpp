/* cf-test
purpose = "Define the defaulted operator on a class template specialization."
clauses = ["class.spaceship", "temp.class"]
mode = "run"
result = 42
*/
#include <compare>
template<class T> struct Pair {
  T x, y;
  auto operator<=>(const Pair &) const = default;
};
int main() {
  Pair<long> a{20, 22}, b{20, 21};
  return a > b ? 42 : 1;
}
