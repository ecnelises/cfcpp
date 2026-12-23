/* cf-test
purpose = "Resolve a member alias in a constructor template constraint."
clauses = ["over.match.class.deduct", "temp.deduct.guide", "temp.constr.decl"]
mode = "run"
result = 42
*/
#include <array>
#include <concepts>
template <class E> struct M {
  using Item = typename E::type;
  template <class I>
    requires std::same_as<Item, I>
  constexpr M(E e, I i) {}
};
struct X {
  using type = int;
};
int main() {
  M m(X{}, 42);
  return 42;
}
