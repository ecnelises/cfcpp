/* cf-test
purpose = "A member can use a later declaration in a default argument"
clauses = ["temp.inst","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct S {
  static constexpr int f(int n = answer()) { return n; }
  static constexpr int answer() { return 42; }
};
int main() { return S<int>::f(); }
