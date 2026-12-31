/* cf-test
purpose = "An unmarked type cannot satisfy a dependent call requirement."
clauses = ["temp.res", "expr.prim.req"]
mode = "run"
result = 42
*/
struct A {
  using V = int;
};
template<class T> int f() {
  if constexpr (requires { T::V(0); })
    return 0;
  return 42;
}
int main() { return f<A>(); }
