/* cf-test
purpose = "A missing function on a dependent specialization is a failed requirement."
clauses = ["temp.res", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<class T> int f() {
  if constexpr (requires { A<T>::go(); })
    return 0;
  return 42;
}
int main() { return f<int>(); }
