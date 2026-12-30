/* cf-test
purpose = "Look up an unqualified type after the member declarator-id in the target class."
clauses = ["temp.expl.spec", "basic.scope.class"]
mode = "run"
result = 42
*/
template<class T> struct O {
  using U = T;
  U f(U) { return 1; }
};
using X = O<int>;
template<> int X::f(U x) { return x; }
int main() { return X{}.f(42); }
