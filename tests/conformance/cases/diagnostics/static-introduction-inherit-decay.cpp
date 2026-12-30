/* cf-test
purpose = "Reject function decay in a conditional expression across a private base edge."
clauses = ["class.access.base", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  static int f(int i) { return i + 1; }
};
struct Top : private B {};
int main() { return (true ? Top::f : nullptr)(41); } // cf-fail
