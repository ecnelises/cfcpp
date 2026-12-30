/* cf-test
purpose = "Define a constructor specialization when the primary has no inline body."
clauses = ["class.qual", "temp.expl.spec"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  int n;
  O();
};
using Y = O<int>;
template<> Y::O() : n(42) {}
int main() { return Y{}.n; }
