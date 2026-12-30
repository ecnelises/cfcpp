/* cf-test
purpose = "Reject function decay in a conditional expression hidden behind a private using-declaration."
clauses = ["class.access.spec", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  static int f(int i) { return i + 1; }
};
struct Top : public B {
private:
  using B::f;
};
int main() { return (true ? Top::f : nullptr)(41); } // cf-fail
