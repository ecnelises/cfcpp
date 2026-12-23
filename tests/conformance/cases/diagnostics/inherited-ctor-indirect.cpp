/* cf-test
purpose = "Require the constructor using-declaration to name a direct base."
clauses = ["class.inhctor.init", "namespace.udecl"]
mode = "diagnose"
code = "E.ctor.base"
*/
struct A {
  A(int);
};
struct B : A {};
struct C : B {
  using A::A; // cf-fail
};
