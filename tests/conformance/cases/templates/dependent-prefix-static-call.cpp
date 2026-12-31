/* cf-test
purpose = "A valid dependent static call stays available in a simple requirement."
clauses = ["temp.res", "expr.prim.req"]
mode = "run"
result = 42
*/
struct A {
  static int go() { return 42; }
};
template<class T> int f() {
  if constexpr (requires { T::go(); })
    return T::go();
  else
    return 0;
}
int main() { return f<A>(); }
