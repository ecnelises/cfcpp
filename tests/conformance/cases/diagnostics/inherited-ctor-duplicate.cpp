/* cf-test
purpose = "Reject repeated constructor using-declarations for a single direct base."
clauses = ["class.inhctor.init", "namespace.udecl"]
mode = "diagnose"
code = "E.ctor.duplicate"
*/
struct A {
  A(int);
};
struct B : A {
  using A::A;
  using A::A; // cf-fail
};
