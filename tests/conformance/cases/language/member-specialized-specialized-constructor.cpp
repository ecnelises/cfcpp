/* cf-test
purpose = "Specialize a constructor using the injected class name after an alias."
clauses = ["class.qual", "temp.expl.spec"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  int n;
  O() : n(1) {}
};
using Y = O<int>;
template<> Y::O() : n(42) {}
int main() { return Y{}.n; }
