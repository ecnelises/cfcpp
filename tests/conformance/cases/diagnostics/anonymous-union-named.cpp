/* cf-test
purpose = "An unnamed union type with a declarator does not inject its members."
clauses = ["class.union.anon","basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
int f() {
  union {
    int a;
    int b;
  } x;
  a = 42; // cf-fail
  return x.a;
}
