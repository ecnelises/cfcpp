/* cf-test
purpose = "Reject using enum with an inaccessible base enum type."
clauses = ["class.access", "enum.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E { v = 42 };
};
struct B : A {
  using enum A::E; // cf-fail
};
int main() { return B::v; }
