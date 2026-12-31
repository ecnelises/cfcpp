/* cf-test
purpose = "An explicit typename enables the functional conversion."
clauses = ["temp.res", "expr.prim.req.type"]
mode = "run"
result = 42
*/
struct A {
  using V = int;
};
template<class T> int f() {
  if constexpr (requires { typename T::V; })
    return typename T::V(42);
  return 0;
}
int main() { return f<A>(); }
