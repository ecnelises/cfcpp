/* cf-test
purpose = "A nullptr_t operand cannot implicitly initialize a bool function parameter."
clauses = ["dcl.init", "conv.bool", "over.best.ics"]
mode = "diagnose"
code = "E.overload.none"
*/
void take(bool);
void f() { take(nullptr); } // cf-fail
