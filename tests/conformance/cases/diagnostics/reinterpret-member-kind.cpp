/* cf-test
purpose = "A pointer to a data member cannot become a pointer to a member function."
clauses = ["expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
struct A { int x; };
auto p = reinterpret_cast<int (A::*)()>(&A::x); // cf-fail
