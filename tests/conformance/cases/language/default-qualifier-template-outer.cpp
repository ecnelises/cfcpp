/* cf-test
purpose = "Use an outer class qualifier in a delayed template member default."
clauses = ["dcl.fct.default", "temp.inst"]
mode = "run"
result = 42
*/
struct E {
  static constexpr int v = 42;
};
template<class T> struct S {
  int f(int E = E::v) { return E; }
};
int main() { return S<int>{}.f(); }
