/* cf-test
purpose = "Reject a private parameter alias inaccessible to the nominated constructor."
clauses = ["basic.lookup.unqual", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base {
  using I = int;
};
struct A {
  A(int);
};
class B {
  using I = int;
  friend A::A(I); // cf-fail
};
int main() { return 42; }
