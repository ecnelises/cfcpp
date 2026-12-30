/* cf-test
purpose = "Make a requirement false for ambiguous callback deduction."
clauses = ["temp.deduct.call", "expr.prim.req.simple"]
mode = "run"
result = 42
*/
struct A {
  static int f(int n) { return n + 1; }
  static char f(char);
};
template<class T> int g(T (*p)(T)) { return p(41); }
template<class T>
concept Can = requires { g(T::f); };
static_assert(!Can<A>);
int main() { return 42; }
