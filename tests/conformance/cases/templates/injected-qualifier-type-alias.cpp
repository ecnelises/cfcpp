/* cf-test
purpose = "A type alias supplies the lookup context without changing the injected name."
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
int main() { return get<A::B::yes>(); }
