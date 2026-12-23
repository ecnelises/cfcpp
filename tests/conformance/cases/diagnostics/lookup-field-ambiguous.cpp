/* cf-test
purpose = "Ambiguous inherited fields block a global lookup."
clauses = ["class.member.lookup", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.class.ambiguous"
*/
int value;
struct A {
  int value;
};
struct B {
  int value;
};
struct D : A, B {
  int read() { return value; } // cf-fail
};
