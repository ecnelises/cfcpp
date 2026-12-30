/* cf-test
purpose = "Stop at the first non-equivalent element of an array subobject."
clauses = ["class.spaceship", "class.compare.default"]
mode = "run"
result = 42
*/
#include <compare>
int count;
struct A {
  int x;
  std::strong_ordering operator<=>(const A &y) const {
    ++count;
    return x <=> y.x;
  }
};
struct X {
  A data[3];
  auto operator<=>(const X &) const = default;
};
int main() {
  return (X{{1, 2, 3}} <=> X{{1, 3, 2}}) < 0 && count == 2 ? 42 : 1;
}
