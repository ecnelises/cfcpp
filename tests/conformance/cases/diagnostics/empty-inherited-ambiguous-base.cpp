/* cf-test
purpose = "Ambiguous base initialization deletes the implicit derived default constructor despite a using-declaration."
clauses = ["class.default.ctor", "class.inhctor.init"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
struct B {
  int n = 42;
  B(int v = 42) : n(v) {}
  B(float f = 0) : n(10) {}
};
struct D : B {
  D(int, int);
  using B::B;
};
int main() {
  D d{}; // cf-fail
  return d.n;
}
