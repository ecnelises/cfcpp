/* cf-test
purpose = "A dependent missing callable fails the requirement."
clauses = ["temp.res", "expr.prim.req"]
mode = "run"
result = 42
*/
struct A {};
template<class T> int f() {
  if constexpr (requires { T::go(); })
    return 0;
  else
    return 42;
}
int main() { return f<A>(); }
