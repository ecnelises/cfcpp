/* cf-test
purpose = "Find a sibling specialized member from the initializer."
clauses = ["temp.expl.spec", "class.static.data"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> int X::m = 40;
template<> int X::n = m + 2;
int main() { return X::n; }
