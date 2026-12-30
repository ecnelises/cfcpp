/* cf-test
purpose = "Reject a static function call through an object across a private base edge."
clauses = ["class.access.base", "namespace.udecl"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct B {
public:
  static int f(int i) { return i + 1; }
};
struct Top : private B {};
int main() { return Top{}.f(41); } // cf-fail
