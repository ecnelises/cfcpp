/* cf-test
purpose = "Respect access on a user-provided derived default constructor."
clauses = ["class.default.ctor", "dcl.init.list"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  int n = 42;
  B() = default;
  B(int) {}
};
class D : public B {
public:
  using B::B;

private:
  D() {}
};
int main() {
  D d{}; // cf-fail
  return d.n;
}
