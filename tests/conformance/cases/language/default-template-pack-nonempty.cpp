/* cf-test
purpose = "A nonempty list selects the list overload in the presence of a variadic default constructor."
clauses = ["over.match.list", "class.default.ctor"]
mode = "run"
result = 42
*/
#include <type_traits>
#include <initializer_list>
struct B {
  int n;
  template<class... U> B(U... u) noexcept : n(42 - sizeof...(u)) {}
  B(std::initializer_list<int> l) : n(1) {}
};
struct C {
  B b;
};
static_assert(std::is_nothrow_default_constructible_v<C>);
int main() {
  C c;
  B b{1};
  return b.n == 1 ? c.b.n : 2;
}
