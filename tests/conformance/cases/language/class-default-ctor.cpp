/* cf-test
purpose = "Supply a constructor default from a later class member."
clauses = ["class.mem", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct S {
  int n;
  S(int v = answer()) : n(v) {}
  static int answer() { return 42; }
};
int main() {
  S x;
  return x.n;
}
