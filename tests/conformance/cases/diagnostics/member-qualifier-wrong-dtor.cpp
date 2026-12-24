/* cf-test
purpose = "Require the destructor name to identify the explicitly selected class."
clauses = ["class.dtor", "expr.ref"]
mode = "diagnose"
code = "E.dtor.type"
*/
struct A {
  ~A() {}
};
struct B : A {
  ~B() {}
};
void f(B &b) { b.A::~B(); } // cf-fail
