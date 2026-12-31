/* cf-test
purpose = "Reject a granting scope alias inaccessible to the conversion function."
clauses = ["basic.lookup.unqual", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct Base {
  using I = int;
};
struct A {
  operator int();
};
class B {
  using I = int;
  friend A::operator I(); // cf-fail
};
int main() { return 42; }
