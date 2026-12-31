/* cf-test
purpose = "Diagnose an unresolved conversion type."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct Base {
  using I = int;
};
struct A {
  operator int();
};
class B {
  friend A::operator I(); // cf-fail
};
int main() { return 42; }
