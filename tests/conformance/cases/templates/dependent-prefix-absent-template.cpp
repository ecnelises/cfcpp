/* cf-test
purpose = "A missing static function template does not cause a hard type error."
clauses = ["temp.res", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<class T> int f() {
  if constexpr (requires { A<T>::template go<int>(); })
    return 0;
  return 42;
}
int main() { return f<int>(); }
