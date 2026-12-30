/* cf-test
purpose = "Use an explicit constructor for a dependent class destination."
clauses = ["expr.type.conv", "dcl.init"]
mode = "run"
result = 42
*/
struct P {
  explicit P(int n) : x(n) {}
  int x;
};
template<class T> T make(int x) { return T(x); }
int main() { return make<P>(42).x; }
