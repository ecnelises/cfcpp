/* cf-test
purpose = "A constructor skips invalid dependent defaults when given arguments"
clauses = ["temp.inst","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct S {
  int n;
  S(int x = T::missing()) : n(x) {}
};
int main() { return S<int>(42).n; }
