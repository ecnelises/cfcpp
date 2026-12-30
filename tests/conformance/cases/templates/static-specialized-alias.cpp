/* cf-test
purpose = "Use a type alias to specialize a static data member."
clauses = ["temp.expl.spec", "dcl.typedef"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  static int n;
};
using Y = O<int>;
template<> int Y::n = 42;
int main() { return Y::n; }
