/* cf-test
purpose = "Reject a static function call across a private base edge."
clauses = ["class.access.base", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  static constexpr int f(int i) { return i + 1; }
};
struct Top : private B {};
int main() { return Top::f(41); } // cf-fail
