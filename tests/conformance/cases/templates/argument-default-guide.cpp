/* cf-test
purpose = "An implicit deduction guide does not instantiate a supplied default"
clauses = ["temp.inst","dcl.fct.default","over.match.class.deduct"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct S {
  int n;
  S(T t, int x = T::missing()) : n(t + x) {}
};
int main() { return S(40, 2).n; }
