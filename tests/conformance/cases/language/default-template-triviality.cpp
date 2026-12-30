/* cf-test
purpose = "Keep the triviality of an inherited default with a derived constructor template."
clauses = ["over.match.list", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct B {
  int n = 42;
  B() = default;
};
struct D : B {
  using B::B;
  template<class T> D(T) { n = 1; }
};
static_assert(std::is_trivially_default_constructible_v<D> ==
              std::is_trivially_default_constructible_v<B>);
int main() {
  D d;
  return d.n;
}
