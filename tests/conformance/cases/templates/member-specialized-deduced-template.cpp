/* cf-test
purpose = "Deduce the arguments of the member template in the aliased qualifier's scope."
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T> struct O {
  template<class U> int f(U) { return 1; }
};
using X = O<int>;
template<> template<> int X::f(int i) { return i; }
int main() { return X{}.f(42); }
