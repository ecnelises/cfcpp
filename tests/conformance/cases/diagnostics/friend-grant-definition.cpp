/* cf-test
purpose = "A friend declaration cannot supply a definition of the qualified member it names."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.friend.definition"
*/
struct A { int f(); };
struct B {
  friend int A::f() { return 0; } // cf-fail
};
