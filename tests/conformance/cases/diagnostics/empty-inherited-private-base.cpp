/* cf-test
purpose = "Reject an inaccessible base constructor when creating a reference temporary."
clauses = ["class.default.ctor", "class.access.base"]
mode = "diagnose"
code = "E.ctor.deleted"
*/
class B {
  B() {}

public:
  int n = 42;
  B(int) {}
};
struct D : B {
  using B::B;
};
int take(const D &d) { return d.n; }
int main() { return take({}); } // cf-fail
