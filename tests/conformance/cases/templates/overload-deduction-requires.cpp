/* cf-test
purpose = "Form a dependent requirement containing a successful callback deduction."
clauses = ["temp.deduct.call", "expr.prim.req.simple"]
mode = "run"
result = 42
*/
struct A {
  static int f(int n) { return n + 1; }
  static int f(char);
};
template<class T> int g(T (*p)(T)) { return p(41); }
template<class T>
concept Can = requires { g(T::f); };
static_assert(Can<A>);
int main() { return g(A::f); }
