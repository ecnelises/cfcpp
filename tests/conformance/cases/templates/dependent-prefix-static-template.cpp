/* cf-test
purpose = "A qualified static member function template with explicit arguments can be called."
clauses = ["temp.res", "expr.prim.req"]
mode = "run"
result = 42
*/
struct A {
  template<class V> static int go() { return 42; }
};
template<class T> int f() {
  if constexpr (requires { T::template go<int>(); })
    return T::template go<int>();
  return 0;
}
int main() { return f<A>(); }
