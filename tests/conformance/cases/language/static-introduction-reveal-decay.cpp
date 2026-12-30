/* cf-test
purpose = "Permit function decay in a conditional expression through a public using-declaration."
clauses = ["class.access", "namespace.udecl"]
mode = "run"
result = 42
*/
struct B {
protected:
  static int f(int i) { return i + 1; }
};
struct Top : private B {
public:
  using B::f;
};
int main() { return (true ? Top::f : nullptr)(41); }
