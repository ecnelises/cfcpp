/* cf-test
purpose = "Reject an explicit alignment weaker than the natural alignment."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.sema"
*/
struct X {
  using Type = int;
  static constexpr int width = 8;
  int n;
};
template<class T> int f(T param) {
  alignas(1) int v = 42; // cf-fail
  return v;
}
int main() { return f(X{}); }
