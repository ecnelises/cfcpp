/* cf-test
purpose = "Reject a class using-declaration naming an unrelated class."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct B {};

struct C {
  using B::operator=; // cf-fail
};
int main() { return 42; }
