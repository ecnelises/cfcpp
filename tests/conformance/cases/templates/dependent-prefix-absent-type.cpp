/* cf-test
purpose = "A missing nested type fails a type requirement."
clauses = ["temp.res", "expr.prim.req.type"]
mode = "run"
result = 42
*/
struct A {};
template<class T> int f() {
  if constexpr (requires { typename T::X; })
    return 0;
  return 42;
}
int main() { return f<A>(); }
