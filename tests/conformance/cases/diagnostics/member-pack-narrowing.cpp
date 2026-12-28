/* cf-test
purpose = "Check narrowing after expanding a class pack inside a nonconstant expression."
clauses = ["temp.variadic", "temp.mem"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<int... Ns> int sum() { return (Ns + ... + 30); }
template<class... U> struct A {
  template<class... V> int eval(V... v) {
    int a[] = {((sizeof(U) + sizeof(V) + sum<sizeof(U)...>() - 36) + ... + 30)}; // cf-fail
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(short(), 2); }
