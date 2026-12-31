/* cf-test
purpose = "A static data member in a requirement is an expression."
clauses = ["temp.res", "expr.prim.req"]
mode = "run"
result = 42
*/
struct A {
  static constexpr int value = 42;
};
template<class T> int f() {
  if constexpr (requires { T::value; })
    return T::value;
  return 0;
}
int main() { return f<A>(); }
