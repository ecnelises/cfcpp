/* cf-test
purpose = "Require an inherited member on mutable and const receivers."
clauses = ["temp.inst", "expr.prim.req"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct D : Base {
  using Base::operator=;
  int extra;
};
template<class A, class B>
concept Update = requires(A &a, const B &b) { a.operator=(b); };
int main() {
  Base src{20};
  D obj{{0}, 22};
  static_assert(Update<D, Base>);
  static_assert(!Update<const D, Base>);
  obj = src;
  return obj.n + obj.extra;
}
