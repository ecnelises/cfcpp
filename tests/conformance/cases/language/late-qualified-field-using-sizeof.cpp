/* cf-test
purpose = "Project a using-declaration for an unevaluated size."
clauses = ["expr.prim.id", "namespace.udecl"]
mode = "run"
result = 42
*/
template<class T> struct K {
  static constexpr int n = sizeof(T::x);
};
class B {
protected:
  int x;
};
struct A : B {
  using B::x;
};
int main() { return K<A>::n == sizeof(int) ? 42 : 0; }
