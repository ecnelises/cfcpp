/* cf-test
purpose = "Reject an unrelated qualifier."
clauses = ["temp.arg.nontype"]
mode = "diagnose"
code = "E.overload.none"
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
int main() { return get<B::X::yes>(); } // cf-fail
