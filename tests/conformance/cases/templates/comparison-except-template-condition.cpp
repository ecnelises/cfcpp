/* cf-test
purpose = "Evaluate the written spaceship and implicit equality conditions for two specializations."
clauses = ["except.spec", "class.compare.default", "class.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
template<class T> struct X {
  int a;
  auto operator<=>(const X &) const noexcept(sizeof(T) == 4) = default;
};
int main() {
  X<char> a{};
  X<int> b{};
  return !noexcept(a == a) && !noexcept(a <=> a) && noexcept(b == b) &&
                 noexcept(b <=> b)
             ? 42
             : 1;
}
