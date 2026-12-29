/* cf-test
purpose = "Reject an inaccessible explicitly defaulted base operator."
clauses = ["namespace.udecl", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
private:
  B &operator=(const B &) = default;
};
struct D : B {
  using B::operator=; // cf-fail
};
int main() { return 42; }
