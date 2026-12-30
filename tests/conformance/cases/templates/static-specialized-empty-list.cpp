/* cf-test
purpose = "Distinguish an empty braced initializer from a declaration without one."
clauses = ["temp.expl.spec", "dcl.init.list"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> int X::n{};
int main() { return X::n + 42; }
