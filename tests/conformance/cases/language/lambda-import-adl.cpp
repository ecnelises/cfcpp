/* cf-test
purpose = "Preserve argument-dependent lookup for functions imported outside a generic closure"
clauses = ["basic.lookup.unqual", "namespace.udecl", "expr.prim.lambda.capture", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace lib {
template <class T> constexpr int pick(T) { return 10; }
} // namespace lib
namespace data {
struct X {
  int n;
  friend constexpr int pick(X x) { return x.n; }
};
} // namespace data
struct S {
  int n = 32;
  constexpr int pick(data::X) const { return 5; }
  constexpr int run() const {
    using lib::pick;
    return [this](auto x) { return pick(data::X{n}) + pick(x); }(0);
  }
};
static_assert(S{}.run() == 42);
int main() { return S{}.run(); }
