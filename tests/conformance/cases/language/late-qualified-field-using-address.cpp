/* cf-test
purpose = "Preserve the naming class for a qualified member address."
clauses = ["expr.prim.id", "expr.unary.op"]
mode = "run"
result = 42
*/
template<class T> struct K {
  static constexpr auto p = &T::x;
};
class B {
protected:
  int x;
};
struct A : B {
  using B::x;
};
int main() { return K<A>::p != nullptr ? 42 : 0; }
