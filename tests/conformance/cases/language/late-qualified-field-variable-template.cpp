/* cf-test
purpose = "Substitute the qualifier inside a variable template initializer."
clauses = ["temp.dep", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T> constexpr bool c = requires { T::x; };
struct A {
  int x;
};
int main() { return c<A> ? 42 : 0; }
