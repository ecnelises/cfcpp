/* cf-test
purpose = "A missing static value fails a simple requirement."
clauses = ["temp.res", "expr.prim.req.simple"]
mode = "run"
result = 42
*/
struct A {};
template<class T> int f() {
  if constexpr (requires { T::value; })
    return 0;
  return 42;
}
int main() { return f<A>(); }
