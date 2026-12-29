/* cf-test
purpose = "An unrelated operator spelling does not introduce a new member."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.sema"
*/
struct B {};

struct C : B {
  using B::operator+=; // cf-fail
};
int main() { return 42; }
