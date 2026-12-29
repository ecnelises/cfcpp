/* cf-test
purpose = "Reject an inaccessible assignment reintroduced through an intermediate base."
clauses = ["namespace.udecl", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {};

struct B : A {
private:
  using A::operator=;
};
struct D : B {
  using B::operator=; // cf-fail
};
int main() { return 42; }
