/* cf-test
purpose = "Slicing a derived object by value calls the base copy constructor"
clauses = ["expr.static.cast", "expr.type.conv", "dcl.init"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Base {
  int n;
  Base() : n(41) {}
  Base(const Base &other) : n(other.n + 1) {}
};
struct D : Base {};
static_assert(std::is_same_v<decltype(static_cast<Base>(D{})), Base>);
int main() {
  D d;
  return static_cast<Base>(d).n;
}
