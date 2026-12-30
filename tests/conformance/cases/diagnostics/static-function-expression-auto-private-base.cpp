/* cf-test
purpose = "Require an accessible path to an inherited static function."
clauses = ["dcl.spec.auto", "class.access.base"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct Base {
  static int cb(int n) { return n + 1; }
};
struct A : private Base {
  static int f(int x) { return x + 1; }
};

int main() {
  auto p = A{}.cb; // cf-fail
  return p(41);
}
