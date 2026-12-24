/* cf-test
purpose = "Let a requires-expression query private access separately for each argument."
clauses = ["class.friend", "temp.variadic", "expr.prim.req"]
mode = "run"
result = 42
years = [26]
*/
template <class... T> class X {
  friend T...;
  int n = 42;
};
struct A {
  template <class U> static constexpr bool ok = requires(U u) { u.n; };
};
static_assert(A::ok<X<A>>);
static_assert(!A::ok<X<int>>);
int main() { return 42; }
