/* cf-test
purpose = "Reject calls to a private assignment using-declaration."
clauses = ["namespace.udecl", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  int i;
};
struct D : B {
private:
  using B::operator=;

public:
  int j;
};
int main() {
  D d{{10}, 22};
  B b{20};
  d = b; // cf-fail
  return d.i + d.j;
}
