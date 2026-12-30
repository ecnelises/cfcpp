/* cf-test
purpose = "Replace only the matching overload in the specialization."
clauses = ["temp.expl.spec", "over.match"]
mode = "run"
result = 42
*/
template<class T> struct O {
  int f(int) { return 1; }
  int f(double) { return 2; }
};
using X = O<char>;
template<> int X::f(int) { return 40; }
int main() { return X{}.f(0) + X{}.f(1.); }
