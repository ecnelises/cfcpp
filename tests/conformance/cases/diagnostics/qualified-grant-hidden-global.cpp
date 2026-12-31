/* cf-test
purpose = "Keep the class alias even when a global alias would match the constructor."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.member.definition"
*/
using I = int;
struct A {
  using I = double;
  A(int);
};
class B {
  friend A::A(I); // cf-fail
};
int main() { return 42; }
