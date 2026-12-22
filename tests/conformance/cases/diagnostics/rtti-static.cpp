/* cf-test
purpose = "A run-time downcast requires a polymorphic source class."
clauses = ["expr.dynamic.cast"]
mode = "diagnose"
code = "E.cast.polymorphic"
*/
struct A {};
struct B : A {};
B* down(A* p) { return dynamic_cast<B*>(p); } // cf-fail
