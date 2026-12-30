/* cf-test
purpose = "Keep parenthesized aggregate initialization for a class target."
clauses = ["expr.type.conv", "dcl.init"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
template<class T> T make(int x) { return T(x); }
int main() { return make<X>(42).n; }
