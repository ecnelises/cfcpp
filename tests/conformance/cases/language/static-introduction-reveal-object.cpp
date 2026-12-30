/* cf-test
purpose = "Permit a static function call through an object through a public using-declaration."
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
int main() { return Top{}.f(41); }
