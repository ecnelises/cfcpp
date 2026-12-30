/* cf-test
purpose = "Resolve a dependent member default at class template instantiation."
clauses = ["dcl.fct.default", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct S {
  enum class E { v = 42 };
  int f(E E = E::v) { return int(E); }
};
int main() { return S<int>{}.f(); }
