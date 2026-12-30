/* cf-test
purpose = "Reject a static function call hidden behind a private using-declaration."
clauses = ["class.access.spec", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
public:
  static constexpr int f(int i) { return i + 1; }
};
struct Top : public B {
private:
  using B::f;
};
int main() { return Top::f(41); } // cf-fail
