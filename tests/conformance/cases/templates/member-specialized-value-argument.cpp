/* cf-test
purpose = "Resolve an alias of a class with a non-type template argument."
clauses = ["temp.expl.spec", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<int N> struct O {
  int f() { return N; }
};
using X = O<1>;
template<> int X::f() { return 42; }
int main() { return X{}.f(); }
