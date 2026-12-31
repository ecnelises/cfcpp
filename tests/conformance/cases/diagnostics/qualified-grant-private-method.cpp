/* cf-test
purpose = "Check access to the selected constructor in the granting class."
clauses = ["basic.lookup.unqual", "class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  using I = int;

private:
  A(I);
};
class B {
  friend A::A(I); // cf-fail
};
int main() { return 42; }
