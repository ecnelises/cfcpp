/* cf-test
purpose = "Match both template heads of an explicitly named member template."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct O {
  template<class U> int f(U) { return 1; }
};
using X = O<int>;
template<> template<> int X::f<int>(int i) { return i; }
int main() { return X{}.f(42); }
