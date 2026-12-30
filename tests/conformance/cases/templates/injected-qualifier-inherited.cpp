/* cf-test
purpose = "Use an enumerator found through the derived class and the injected base name."
clauses = ["temp.arg.nontype"]
mode = "run"
result = 42
*/
struct B {
  enum Choice { no, yes };
  static constexpr int val = 42;
  using I = int;
  static int f() { return 42; }
};
struct D : B {};
using A = B;
template<B::Choice V> constexpr int get() { return V == B::yes ? 42 : 0; }
int main() { return get<D::B::B::yes>(); }
