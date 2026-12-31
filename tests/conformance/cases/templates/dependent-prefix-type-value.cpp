/* cf-test
purpose = "A dependent type cannot satisfy a simple value requirement."
clauses = ["temp.res", "expr.prim.req"]
mode = "run"
result = 42
*/
struct A {
  using V = int;
};
template<class T> int f() {
  if constexpr (requires { T::V; })
    return 0;
  return 42;
}
int main() { return f<A>(); }
